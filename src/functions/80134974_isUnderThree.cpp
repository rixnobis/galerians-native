#include "ported.h"
#include "registry.h"

// 80134974  s32 isUnderThree(s32 number)
//
// Returns 1 for 0, 1 and 2, and 0 for everything else.
//
// Side effects: none.

using namespace game;

namespace {

}  // namespace

s32 game::isUnderThree(s32 number) { return number >= 0 && number < 3; }

namespace {

// Forgets the negative ones.
s32 isUnderThreeBroken(s32 number) { return number < 3; }

}  // namespace

PORT(0x80134974, isUnderThree, isUnderThreeBroken)
