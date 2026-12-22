#include "ported.h"
#include "registry.h"

// 8013f50c  s32 endState13(Actor* actor, unused, unused, u32 leftover)
//
// A turn of an actor in state 13, for the player and others alike. takeHit (801404b4h) first, and 1 when it says that there was a hit. Otherwise, when the animation has ended, by bit 1 of the flags, the state becomes 0, and bit 6 of the flags is set. Returns 0 then.
// takeHit gets the $a3 this was called with.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <u32 more>
s32 end(u32 base, u32 leftover) {
    const Actor actor{base};
    if (takeHitWith(base, base, leftover)) return 1;
    if (actor.flags() & 2) {
        actor.flags() |= more;
        actor.state() = 0;
    }
    return 0;
}

s32 endState13(u32 actor, u32, u32, u32 leftover) { return end<0x40>(actor, leftover); }

// Leaves the flag.
s32 endState13Broken(u32 actor, u32, u32, u32 leftover) { return end<0>(actor, leftover); }

}  // namespace

PORT(0x8013f50c, endState13, endState13Broken)
