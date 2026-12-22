#include "ported.h"
#include "registry.h"

// 8012ce0c  int turnHeading(Actor* actor, s16 divisor, u16 target)
//
// Turns an actor's heading, the halfword at +1814h, 4096 to a turn, part of the way to target: adds the difference, the short way round, divided by
// divisor and rounded toward zero. Returns 1 when there was a difference and 0 when there was none, in which case nothing is written. A difference
// smaller than the divisor adds nothing and still returns 1, so it never quite gets there. The sum isn't brought back to one turn.
// A divisor of zero traps, but only when there is something to turn.
//
// 8012cf4c  s16 wrapAngle(s16 angle)
//
// Brings an angle to -2048..2047: the low 12 bits, taken as signed.
//
// Side effects: the heading.

using namespace game;

s16 game::wrapAngle(s16 angle) { return (angle & 0xfff) - ((angle & 0x800) << 1); }

namespace {

// Leaves it between 0 and 4095.
s16 wrapAngleBroken(s16 angle) { return angle & 0xfff; }

template <s16 (*wrap)(s16)>
s32 turn(Ptr<Actor> actor, s16 divisor, u16 target) {
    const s16 difference = wrap(target - (*actor).heading());
    if (difference == 0) return 0;
    (*actor).heading() += divide(difference, divisor);
    return 1;
}

}  // namespace

s32 game::turnHeading(Ptr<Actor> actor, s16 divisor, u16 target) { return turn<wrapAngle>(actor, divisor, target); }

namespace {

// Always turns the same way.
s32 turnHeadingBroken(Ptr<Actor> actor, s16 divisor, u16 target) { return turn<wrapAngleBroken>(actor, divisor, target); }

}  // namespace

PORT(0x8012cf4c, wrapAngle, wrapAngleBroken)
PORT(0x8012ce0c, turnHeading, turnHeadingBroken)
