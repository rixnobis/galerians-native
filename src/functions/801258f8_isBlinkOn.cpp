#include "ported.h"
#include "registry.h"
#include "saving.h"

// 801258f8  bool isBlinkOn()
//
// Returns 1 when the signed halfword at 801912c0h is -1 and bit 4 of the word at 801e2288h is clear, and otherwise 0. That word may be a counter of frames, near the one at 801e2282h, and the name is a guess from that.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 bit>
s32 test() { return read<s16>(0x801912c0) == -1 && !(read<u32>(0x801e2288) & bit); }

}  // namespace

s32 game::isBlinkOn() { return test<0x10>(); }

namespace {

s32 isBlinkOnBroken() { return test<0x20>(); }

}  // namespace

PORT(0x801258f8, isBlinkOn, isBlinkOnBroken)
