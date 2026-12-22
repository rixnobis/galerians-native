#include "ported.h"
#include "registry.h"

// 8013e6c8  s32 swing(Actor* actor, unused, unused, u32 leftover)
//
// An attack before it can hit, state 2. takeHit (801404b4h) first: after a hit the result is 1, else 0. When the frame of the animation has a part that strikes, by the halfword at +60h of it without bit 0, the state becomes 3, and when there was none and the animation has ended, by bit 1 of the flags, 0.
//
// Side effects: those.

using namespace game;

namespace {

template <u16 parts>
s32 swingWith(u32 base, u32 leftover) {
    const Actor actor{base};
    if (takeHitWith(base, base, leftover)) return 1;
    if (read<u16>((*actor.frame()).base + 0x60) & parts) {
        actor.state() = 3;
    } else if (actor.flags() & 2) {
        actor.state() = 0;
    }
    return 0;
}

}  // namespace

s32 game::swing(u32 actor, u32, u32, u32 leftover) { return swingWith<0xfffe>(actor, leftover); }

namespace {

// Counts bit 0.
s32 swingBroken(u32 actor, u32, u32, u32 leftover) { return swingWith<0xffff>(actor, leftover); }

}  // namespace

PORT(0x8013e6c8, swing, swingBroken)
