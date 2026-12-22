#include "ported.h"
#include "registry.h"

// 8013e7d0  s32 recover(Actor* actor, unused, unused, u32 leftover)
//
// An attack that is over, state 4. takeHit (801404b4h) first: after a hit the result is 1, else 0, and when the animation has ended, by bit 1 of the flags, the actor stands (stand, 80143c94h).
//
// Side effects: those.

using namespace game;

namespace {

template <u32 ended>
s32 recoverFrom(u32 base, u32 leftover) {
    if (takeHitWith(base, base, leftover)) return 1;
    if (Actor{base}.flags() & ended) stand(base);
    return 0;
}

}  // namespace

s32 game::recover(u32 actor, u32, u32, u32 leftover) { return recoverFrom<2>(actor, leftover); }

namespace {

// Doesn't wait.
s32 recoverBroken(u32 actor, u32, u32, u32 leftover) { return recoverFrom<0xffffffff>(actor, leftover); }

}  // namespace

PORT(0x8013e7d0, recover, recoverBroken)
