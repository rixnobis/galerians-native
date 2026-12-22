#include "ported.h"
#include "registry.h"

// 801496f0  int quarterAtLeast12(int value)
//
// (value + 48) / 4, rounded towards zero, and no less than 12. There is no upper limit. The addition wraps.
// The first claim said "no more than 12": the branch over the constant was read as if it were taken when the quarter is under 12.
//
// Side effects: none.

using namespace game;

namespace {

}  // namespace

s32 game::quarterAtLeast12(s32 value) {
    const s32 quarter = (value + 48) / 4;
    return quarter < 12 ? 12 : quarter;
}

namespace {

// Has no lower limit.
s32 quarterAtLeast12Broken(s32 value) { return (value + 48) / 4; }

}  // namespace

PORT(0x801496f0, quarterAtLeast12, quarterAtLeast12Broken)
