#include "ported.h"
#include "registry.h"

// 80142e00  s32 react(Actor* actor, s16 unknown, s16 amount, u32 leftover)
//
// Has an actor react to a hit, by the kind of it, with the amount it takes. When bit 1 of the halfword at +176eh isn't set it was hit by a limb: reactToLimb (801421a8h), if stateClass (801402ach) gives the actor's state more than 0, and otherwise nothing, and the result is 0.
// With that bit the byte at +1758h says what it was, and a function goes with each kind:
//   0, 9     reactToShot (8014061ch)
//   1, 10    80140fe4h
//   3        reactToPower (80141d7ch)
//   4        80141a60h
//   5        80141ae8h
//   6        801426ach
//   7 to 27  hurtPlayer (8014281ch), with 1, 0, for 9 and 10 see above, 2, 7, 3, 4, 5, 6, 8, 4, 9, 10, 11, 12, 13, 14, 15, 16 and 9
//   2 and any above 27  nothing
// The four without a name aren't ported. All of them get the same three arguments, and the $a3 this was called with.
// Returns 0 when one of those for the kinds 0 to 5, 9 and 10 returns 0, and else 1.
//
// Side effects: those of the one it calls.

using namespace game;

namespace {

template <s16 for18>
s32 reactTo(u32 base, s16 unknown, s16 amount, u32 a3) {
    const Actor actor{base};
    if (!(actor.wasHit() & 2)) {
        if (stateClass(Ptr<Actor>(base)) <= 0) return 0;
        reactToLimb(base, unknown, amount, a3);
        return 1;
    }
    const u8 kind = read<u8>(base + 0x1758);
    const auto inGuest = [&](u32 function) { return call<s32>(function, base, unknown, amount, a3); };
    switch (kind) {
        case 0:
        case 9: return reactToShot(base, unknown, amount, a3) != 0;
        case 1:
        case 10: return inGuest(0x80140fe4) != 0;
        case 3: return reactToPower(base, unknown, amount, a3) != 0;
        case 4: return inGuest(0x80141a60) != 0;
        case 5: return inGuest(0x80141ae8) != 0;
        case 6: inGuest(0x801426ac); return 1;
    }
    constexpr s16 whiches[] = {1, 0, -1, -1, 2, 7, 3, 4, 5, 6, 8, for18, 9, 10, 11, 12, 13, 14, 15, 16, 9};
    if (kind >= 7 && kind <= 27) hurtPlayer(base, unknown, amount, whiches[kind - 7]);
    return 1;
}

}  // namespace

s32 game::react(u32 actor, s16 unknown, s16 amount, u32 leftover) { return reactTo<4>(actor, unknown, amount, leftover); }

namespace {

// Takes 18 for another one.
s32 reactBroken(u32 actor, s16 unknown, s16 amount, u32 leftover) { return reactTo<9>(actor, unknown, amount, leftover); }

}  // namespace

PORT(0x80142e00, react, reactBroken)
