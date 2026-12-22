#include "ported.h"
#include "registry.h"

// 80145b5c  s32 startTurn(Actor* actor, s16 angle)
//
// Works out how far an actor has to turn from its heading, at +1814h, to an angle, with wayToTurn (80145a7ch), into the halfword at +1818h. When there is nothing to turn that stays as it is, and the result is 1; otherwise it is 0.
//
// Side effects: that halfword.

using namespace game;

namespace {

template <bool always>
s32 start(u32 actor, s16 angle) {
    const s16 way = wayToTurn(read<s16>(actor + 0x1814), angle);
    if (way || always) write<u16>(actor + 0x1818, way);
    return !way;
}

}  // namespace

s32 game::startTurn(u32 actor, s16 angle) { return start<false>(actor, angle); }

namespace {

// Also stores a zero.
s32 startTurnBroken(u32 actor, s16 angle) { return start<true>(actor, angle); }

}  // namespace

PORT(0x80145b5c, startTurn, startTurnBroken)
