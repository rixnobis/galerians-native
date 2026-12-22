#include "ported.h"
#include "registry.h"

// 80143e28  void startAttack(Actor* actor, s16 number)
//
// Gives an actor an animation with setAnimation (8012d2b4h), at the usual speed, with bit 6 of the flags set, which has the pose go over from the one before, and makes its state 2. That it is an attack is a guess, from the state.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 how>
void start(u32 actor, s16 number) {
    Actor{actor}.flags() |= how;
    takeUsualSpeed(actor);
    giveAnimation(actor, number);
    Actor{actor}.state() = 2;
}

void startAttack(u32 actor, s16 number) { start<0x40>(actor, number); }

// Without going over.
void startAttackBroken(u32 actor, s16 number) { start<0>(actor, number); }

}  // namespace

PORT(0x80143e28, startAttack, startAttackBroken)
