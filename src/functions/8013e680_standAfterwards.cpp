#include "ported.h"
#include "registry.h"

// 8013e680  s32 standAfterwards(Scene* scene, Actor* actor)
//
// A turn of an actor in a state that lasts as long as its animation, one of the functions for the use of power by its arguments. takeHit (801404b4h) first, and 1 when it says that there was a hit. Otherwise, when the animation has ended, by bit 1 of the flags, the state becomes 0. Returns 0 then.
// takeHit gets the $a3 this was called with.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <u32 bit>
s32 stand(u32 base, u32 leftover) {
    const Actor actor{base};
    if (takeHitWith(base, base, leftover)) return 1;
    if (actor.flags() & bit) actor.state() = 0;
    return 0;
}

s32 standAfterwards(u32, u32 actor, u32, u32 leftover) { return stand<2>(actor, leftover); }

// Another bit.
s32 standAfterwardsBroken(u32, u32 actor, u32, u32 leftover) { return stand<1>(actor, leftover); }

}  // namespace

PORT(0x8013e680, standAfterwards, standAfterwardsBroken)
