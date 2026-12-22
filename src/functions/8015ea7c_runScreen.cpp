#include "ported.h"
#include "registry.h"

// 8015ea7c  void runScreen(u32 what, u32 other)
//
// Starts the task 8015de90h (801851e8h) in the first free slot, with what and the word at 80191318h, the address the files are loaded to, for its arguments, and waits, a frame at a time and at least one (8018539ch), until it is over: until the bit for its slot is clear in the halfword at 801acb64h, which has one for every
// running task. Before that other goes to the word at 801cb370h, and after it the slot to the halfword at 801cb348h, which is read again every time.
// It has no caller that calls it by name. The name is a guess: 8015de90h begins with things of the pictures around it (8015dd00h, 8015dd64h). If there is no free slot the slot is 0, and what is waited for is the first task, which never ends.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 slot>
void run(u32 what, u32 other) {
    write<u32>(0x801cb370, other);
    write<u16>(0x801cb348, library::startTask(0x8015de90, slot, what, read<u32>(0x80191318)));
    do {
        library::nextFrame();
    } while (read<s16>(0x801acb64) >> (read<s16>(0x801cb348) & 31) & 1);
}

void runScreen(u32 what, u32 other) { run<0>(what, other); }

// Takes the last free slot.
void runScreenBroken(u32 what, u32 other) { run<-1>(what, other); }

}  // namespace

PORT(0x8015ea7c, runScreen, runScreenBroken)
