#include "ported.h"
#include "registry.h"

// 8013b608  void defaultHandler(Thing* thing)
//
// Sets the word at thing+187ch, the one setHandler (8013b7b4h) stores a function's address to, from a table of words at 801c1768h indexed by the signed halfword at
// thing+0. When the halfword at thing+4 is -1 the word becomes zero instead.
//
// Side effects: that word. Returns nothing.

using namespace game;

namespace {

struct Handled : View {
    static constexpr u32 c_size = 0x1880;  // at least
    FIELD(s16, index, 0)
    FIELD(s16, kind, 4)
    FIELD(u32, handler, 0x187c)
};

const Ptr<u32> c_handlers{0x801c1768};

}  // namespace

void game::defaultHandler(Ptr<Actor> actor) {
    const Ptr<Handled> thing(actor.address());
    (*thing).handler() = (*thing).kind() == -1 ? 0 : u32(c_handlers[(*thing).index()]);
}

namespace {

// Doesn't look at the kind.
void defaultHandlerBroken(Ptr<Actor> actor) {
    const Ptr<Handled> thing(actor.address());
    (*thing).handler() = u32(c_handlers[(*thing).index()]);
}

}  // namespace

PORT(0x8013b608, defaultHandler, defaultHandlerBroken)
