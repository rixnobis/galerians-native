#include "ported.h"
#include "registry.h"

// 80145e7c  void playAtOnce(Actor* actor, s16 number)
//
// Has an actor do an animation, from its start in any case, with cutToAnimation (8012d0bch) and at the usual speed. Its state becomes 36, and unless it was that already bit 6 of the flags is set, like in playOut (80145cf4h), but cutToAnimation never has the pose go over from the one before and
// clears that bit again.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u16 state>
void play(u32 base, s16 number) {
    const Actor actor{base};
    if (actor.state() != 36) actor.flags() |= 0x40;
    actor.state() = state;
    takeUsualSpeed(base);
    giveAnimationAtOnce(base, number);
}

void playAtOnce(u32 actor, s16 number) { play<36>(actor, number); }

// Another state.
void playAtOnceBroken(u32 actor, s16 number) { play<35>(actor, number); }

}  // namespace

PORT(0x80145e7c, playAtOnce, playAtOnceBroken)
