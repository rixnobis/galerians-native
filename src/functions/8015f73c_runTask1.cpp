#include "ported.h"
#include "registry.h"

// 8015f73c  void runTask1(u32 a, u32 b, u32 c)
//
// Starts the function 8015eaf8h as a task, slot 0, with the first and the third argument, and waits a frame at a time, at least one, until it has ended: until the bit for its number, the halfword at 801cb34ah, in the one at 801acb64h is clear. The second argument goes to the word at 801cb370h. That is showWithText, which shows the picture with the number that is the second argument.
// If there is no room for a task the number is -1, and it waits for bit 15.
//
// Side effects: those, and what the task does. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 bits>
void run(u32 a, u32 b, u32 c) {
    write<u32>(0x801cb370, b);
    const Ref<s16> slot{0x801cb34a};
    write<u16>(slot.address(), library::startTask(0x8015eaf8, 0, a, c));
    do library::nextFrame(); while (read<s16>(0x801acb64) >> (slot & 31) & bits);
}

void runTask1(u32 a, u32 b, u32 c) { run<1>(a, b, c); }

// Doesn't wait.
void runTask1Broken(u32 a, u32 b, u32 c) { run<0>(a, b, c); }

}  // namespace

PORT(0x8015f73c, runTask1, runTask1Broken)
