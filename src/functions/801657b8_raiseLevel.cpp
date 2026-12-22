#include "ported.h"
#include "registry.h"

// 801657b8  void raiseLevel(int pair, int which, int level)
//
// Four unsigned bytes at 801ccb34h, two pairs of two: the first argument picks the pair and the second the byte in it, and for both any
// nonzero value means the second one. Stores level there when it is greater than what the byte holds, compared as signed
// integers, and only the low byte is stored: 256 always goes through and leaves 0. Does nothing when the halfword at 801afdf8h is
// zero. Two controllers with two vibration motors each would fit; that is a guess.
//
// Side effects: that byte. Returns nothing.

using namespace game;

namespace {

const Ptr<u8> c_levels{0x801ccb34};

}  // namespace

void game::raiseLevel(s32 pair, s32 which, s32 level) {
    if (read<s16>(0x801afdf8) == 0) return;
    const u32 index = (pair != 0) * 2 + (which != 0);
    if (s32(c_levels[index]) < level) c_levels[index] = level;
}

namespace {

// Has the two selectors swapped.
void raiseLevelBroken(s32 pair, s32 which, s32 level) { raiseLevel(which, pair, level); }

}  // namespace

PORT(0x801657b8, raiseLevel, raiseLevelBroken)
