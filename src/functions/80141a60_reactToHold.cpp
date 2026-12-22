#include "ported.h"
#include "registry.h"

// 80141a60  s32 reactToHold(Actor* actor, s16 unknown, s16 amount, u32 leftover)
//
// What react (80142e00h) does for a hit of kind 4. hurtAndTurn (801434f4h) with the amount and -1. Then the time in the halfword at +175ch is 1, the state 12, bit 6 of the flags is set, and setAnimation (8012d2b4h) begins 16 at speed 100, or, for kind 6, 91, with the height, the word at +17cch, at 0.
// Returns 1.
//
// Side effects: those.

using namespace game;

namespace {

template <s16 animation>
s32 reactWith(u32 base, s16 amount, u32 leftover) {
    const Actor actor{base};
    hurtAndTurn(Ptr<Actor>(base), amount, -1, leftover);
    write<u16>(base + 0x175c, 1);
    actor.state() = 12;
    actor.flags() = actor.flags() | 0x40;
    write<u16>(base + 0x74, 100);
    if (actor.kind() == 6) {
        write<u32>(base + 0x17cc, 0);
        giveAnimation(base, 91);
    } else {
        giveAnimation(base, animation);
    }
    return 1;
}

s32 reactToHold(u32 actor, s16, s16 amount, u32 leftover) { return reactWith<16>(actor, amount, leftover); }

// Another animation.
s32 reactToHoldBroken(u32 actor, s16, s16 amount, u32 leftover) { return reactWith<17>(actor, amount, leftover); }

}  // namespace

PORT(0x80141a60, reactToHold, reactToHoldBroken)
