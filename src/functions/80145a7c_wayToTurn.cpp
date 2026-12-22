#include "ported.h"
#include "registry.h"

// 80145a7c  s16 wayToTurn(s16 from, s16 to)
//
// How far it is from one angle to another, 4096 for a whole turn: to - from, and when that is less than -2048 a whole turn more. When it is more than 2048 the result is 4096 less that, so the right amount but always positive, and not the way back it would be with the sign. I think that is a mistake in the game; it is kept.
//
// Side effects: none.

using namespace game;

namespace {

template <bool signs>
s16 turnFrom(s16 from, s16 to) {
    const s32 way = to - from;
    if (s16(way) < 0) return to < from - 2048 ? way + 4096 : way;
    if (from + 2048 < to) return signs ? way - 4096 : 4096 - way;
    return way;
}

}  // namespace

s16 game::wayToTurn(s16 from, s16 to) { return turnFrom<false>(from, to); }

namespace {

// With the sign.
s16 wayToTurnBroken(s16 from, s16 to) { return turnFrom<true>(from, to); }

}  // namespace

PORT(0x80145a7c, wayToTurn, wayToTurnBroken)
