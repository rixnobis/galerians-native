// The C interface the Lua side drives, and the fibers that let a host function call back into MIPS.
//
// A host function runs on its own stack. When it calls guest code it switches back out, and the
// step it was running returns to Lua with "please run this pc". Lua points the emulated CPU there and
// leaves; the emulator's own main loop runs the code. When it returns, the guest stub traps again and
// resume() switches back in. Nothing ever runs the emulator from inside the emulator.

#include <ucontext.h>

#include <cstdio>
#include <cstring>
#include <memory>
#include <unordered_map>

#include "gte.h"
#include "registry.h"

namespace guest {

u8* g_ram = nullptr;
u8* g_scratch = nullptr;
u32* g_gte = nullptr;

namespace {

Function* s_functions = nullptr;

char s_fault[96];

constexpr size_t c_stackSize = 256 * 1024;

struct Fiber {
    ucontext_t context;
    ucontext_t caller;
    std::unique_ptr<u8[]> stack{new u8[c_stackSize]};
    const Function* function;
    bool broken;
    bool done;
    // $a0 to $a3 and $s0.
    u32 registers[5];
    u32 sp;
    // What the fiber wants from the outside, and what it got.
    u32 callPC;
    u32 callArguments[4];
    u32 callSP;
    u32 result;
    u32 a3;
    u32 id;
};

Fiber* s_current = nullptr;
std::unordered_map<u32, std::unique_ptr<Fiber>> s_suspended;
std::unique_ptr<Fiber> s_spare;
u32 s_nextID = 1;

void entry(unsigned low, unsigned high) {
    auto* fiber = reinterpret_cast<Fiber*>((uintptr_t(high) << 32) | uintptr_t(low));
    if (fiber->function->passthrough) {
        // Four words of stack arguments go along; which of them exist is not known here.
        u32 args[8];
        for (unsigned i = 0; i < 8; i++) args[i] = i < 4 ? fiber->registers[i] : read<u32>(fiber->sp + i * 4);
        fiber->result = detail::callGuest(fiber->function->passthrough, args, 8);
    } else {
        auto invoke = fiber->broken ? fiber->function->invokeBroken : fiber->function->invoke;
        fiber->result = invoke(fiber->registers, fiber->sp);
    }
    fiber->done = true;
}

}  // namespace

void add(Function* function) {
    function->next = s_functions;
    s_functions = function;
}

void fault(u32 address, const char* why) {
    if (s_fault[0]) return;
    snprintf(s_fault, sizeof(s_fault), "%08x: %s", address, why);
}

u32 leftoverA3() { return s_current->a3; }
u32 leftoverS0() { return s_current->registers[4]; }

Stack::Stack(u32 size) : m_size((size + 7) & ~7u) { m_address = s_current->sp -= m_size; }
Stack::~Stack() { s_current->sp += m_size; }

u32 detail::callGuest(u32 pc, const u32* args, unsigned count) {
    Fiber* fiber = s_current;
    // o32: the caller owes four words of home space, and arguments past the fourth go above them.
    u32 frame = (count < 4 ? 4 : count) * 4;
    frame = (frame + 7) & ~7u;
    fiber->callPC = pc;
    fiber->callSP = fiber->sp - frame;
    for (unsigned i = 0; i < 4; i++) fiber->callArguments[i] = i < count ? args[i] : 0;
    for (unsigned i = 4; i < count; i++) write<u32>(fiber->callSP + i * 4, args[i]);
    swapcontext(&fiber->context, &fiber->caller);
    return fiber->result;
}

}  // namespace guest

using namespace guest;

extern "C" {

// Mirrored in lua/native.lua.
struct GalStep {
    u32 done;
    u32 fiber;
    u32 v0;
    u32 pc;
    u32 arguments[4];
    u32 sp;
};

struct GalFunction {
    u32 address;
    const char* name;
    u32 returnsValue;
    u32 argumentCount;
};

static void advance(std::unique_ptr<Fiber> fiber, GalStep* step) {
    Fiber* outer = s_current;
    s_current = fiber.get();
    swapcontext(&fiber->caller, &fiber->context);
    s_current = outer;
    memset(step, 0, sizeof(*step));
    step->done = fiber->done;
    step->fiber = fiber->id;
    if (fiber->done) {
        step->v0 = fiber->result;
        s_spare = std::move(fiber);
    } else {
        step->pc = fiber->callPC;
        memcpy(step->arguments, fiber->callArguments, sizeof(step->arguments));
        step->sp = fiber->callSP;
        const u32 id = fiber->id;
        s_suspended[id] = std::move(fiber);
    }
}

void galInit(void* ram, void* scratch) {
    g_ram = static_cast<u8*>(ram);
    g_scratch = static_cast<u8*>(scratch);
}

// The 64 registers of the GTE, the control ones second.
void galGte(u32* registers) { g_gte = registers; }
// For tools/gtetest.sh.
void galGteCommand(u32 code) { gte::command(code); }

u32 galFunction(u32 index, GalFunction* out) {
    for (Function* f = s_functions; f; f = f->next) {
        if (index--) continue;
        *out = {f->address, f->name, f->returnsValue, f->argumentCount};
        return 1;
    }
    return 0;
}

// Registers the function at address as itself, by way of the host. thunk is where its first two
// instructions were moved, followed by a jump to the third.
void galPassthrough(u32 address, u32 thunk) {
    add(new Function{address, "passthrough", true, 4, nullptr, nullptr, thunk, nullptr});
}

// FNV-1a of guest code, to tell that what sits at an address is what was ported.
u32 galHash(u32 address, u32 instructions) {
    u32 hash = 0x811c9dc5;
    for (u32 i = 0; i < instructions * 4; i++) hash = (hash ^ read<u8>(address + i)) * 0x01000193;
    return hash;
}

// registers are $a0 to $a3 and $s0. Returns 0 when no function is registered at that address.
u32 galStart(u32 address, u32 broken, const u32* registers, u32 sp, GalStep* step) {
    const Function* function = s_functions;
    while (function && (function->address != address)) function = function->next;
    if (!function) return 0;
    auto fiber = s_spare ? std::move(s_spare) : std::make_unique<Fiber>();
    fiber->function = function;
    fiber->broken = broken != 0;
    fiber->done = false;
    fiber->id = s_nextID++;
    memcpy(fiber->registers, registers, sizeof(fiber->registers));
    fiber->sp = sp;
    getcontext(&fiber->context);
    fiber->context.uc_stack.ss_sp = fiber->stack.get();
    fiber->context.uc_stack.ss_size = c_stackSize;
    fiber->context.uc_link = &fiber->caller;
    const auto raw = reinterpret_cast<uintptr_t>(fiber.get());
    makecontext(&fiber->context, reinterpret_cast<void (*)()>(entry), 2, unsigned(raw), unsigned(raw >> 32));
    advance(std::move(fiber), step);
    return 1;
}

// The guest code a fiber asked for has returned v0, and left a3 in that register. Returns 0 for an unknown fiber.
u32 galResume(u32 id, u32 v0, u32 a3, GalStep* step) {
    auto it = s_suspended.find(id);
    if (it == s_suspended.end()) return 0;
    auto fiber = std::move(it->second);
    s_suspended.erase(it);
    fiber->result = v0;
    fiber->a3 = a3;
    advance(std::move(fiber), step);
    return 1;
}

// Forgets a fiber that nobody will resume.
void galAbandon(u32 id) { s_suspended.erase(id); }

// The first bad access since the last call, or an empty string.
const char* galFault() {
    static char last[sizeof(s_fault)];
    memcpy(last, s_fault, sizeof(last));
    s_fault[0] = 0;
    return last;
}
}
