#include "ported.h"
#include "registry.h"

// 80141ae8  s32 reactToThrow(Actor* actor, s16 unknown, s16 amount, u32 leftover)
//
// What react (80142e00h) does for a hit of kind 5. hurtAndTurn (801434f4h) with the amount and -1. Then the state is 14, the time in the halfword at +175ch 60, and setAnimation (8012d2b4h) begins one of three animations at speed 100, 20, 22 or 25, that neither of the other two actors, 1 and 2, is in, by the halfword at +72h of those:
//   none of the three taken   any, by rand % 3, in this order
//   20                        25, or 22 when rand is even
//   22                        25, or 20 when it is even
//   20 and 22                 25
//   25                        20, or 22 when it is even
//   20 and 25                 22
//   22 and 25                 20
// With no health left, the halfword at +1824h, it is 24 instead, unless one of the other two is in that.
// And except for the kinds 9, 13, 14 and 33 a cry with playNoteAt (80130cfch), at the place of the actor, as in reactToPower (80141d7ch): tone 0, key 60, volume 100, program 2, or 3 with no health left.
// Returns 1.
//
// Side effects: those.

using namespace game;

namespace {

template <s16 both>
s32 reactWith(u32 base, s16 amount, u32 leftover) {
    const Actor actor{base};
    hurtAndTurn(Ptr<Actor>(base), amount, -1, leftover);
    u32 taken = 0;
    bool isTaken24 = false;
    for (s32 i = 1; i < 3; i++) {
        const Ptr<Actor> other = c_actors + i;
        if (other.address() == base) continue;
        const s16 animation = (*other).animation();
        if (animation == 20) taken |= 1;
        if (animation == 22) taken |= 2;
        if (animation == 25) taken |= 4;
        if (animation == 24) isTaken24 = true;
    }
    const auto pick = [&]() -> s16 {
        if (read<s16>(base + 0x1824) <= 0 && !isTaken24) return 24;
        const auto even = [] { return library::rand() % 2 == 0; };
        switch (taken) {
            case 0: {
                const s32 random = library::rand() % 3;
                return random == 0 ? 20 : random == 1 ? 22 : 25;
            }
            case 1: return even() ? 22 : 25;
            case 2: return even() ? 20 : 25;
            case 3: return both;
            case 4: return even() ? 22 : 20;
            case 5: return 22;
            default: return 20;
        }
    };
    const s16 animation = pick();
    actor.state() = 14;
    write<u16>(base + 0x175c, 60);
    write<u16>(base + 0x74, 100);
    giveAnimation(base, animation);
    const s16 kind = actor.kind();
    if (kind != 9 && kind != 13 && kind != 14 && kind != 33) {
        playNoteAt(Ptr<Bank>(read<u32>(base + 0x183c) + 28), 0, read<s16>(base + 0x1824) > 0 ? 2 : 3, 60, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, 100);
    }
    return 1;
}

s32 reactToThrow(u32 actor, s16, s16 amount, u32 leftover) { return reactWith<25>(actor, amount, leftover); }

// Another one when two are taken.
s32 reactToThrowBroken(u32 actor, s16, s16 amount, u32 leftover) { return reactWith<20>(actor, amount, leftover); }

}  // namespace

PORT(0x80141ae8, reactToThrow, reactToThrowBroken)
