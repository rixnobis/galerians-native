#include "ported.h"
#include "registry.h"

// 8012cea4  int turnToActor(Actor* actor, s16 divisor, s16 other)
//
// turnHeading (8012ce0ch) with one of the four actors for a target: the direction of actor number other as seen from this one, which it keeps in the halfword at
// +1792h + 8 * other. Same result: 1 when it had to turn, 0 when it was facing there already.
//
// Side effects: the heading.

using namespace game;

namespace {

}  // namespace

s32 game::turnToActor(Ptr<Actor> actor, s16 divisor, s16 other) {
    return turnHeading(actor, divisor, (*actor).bearing(other));
}

namespace {

// Turns to the next one.
s32 turnToActorBroken(Ptr<Actor> actor, s16 divisor, s16 other) {
    return turnHeading(actor, divisor, (*actor).bearing(other + 1));
}

}  // namespace

PORT(0x8012cea4, turnToActor, turnToActorBroken)
