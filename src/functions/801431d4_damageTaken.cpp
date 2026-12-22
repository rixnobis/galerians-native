#include "ported.h"
#include "registry.h"

// 801431d4  s16 damageTaken(const Actor* actor, s16 reaction)
//
// What the hit an actor has just had costs it: nothing in state 24. Else by the halfword at +176eh, the kinds of hits: with bit 0, a hit by a limb, the byte at +6 of what the word at +1750h points at; without that but with bit 1,
// damageOf (80143290h) for the hit at +1758h of the actor, and a quarter more, rounded toward zero, when the second argument is 2; with neither, nothing.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 percent>
s16 taken(Ptr<Actor> pointer, s16 reaction) {
    const Actor actor = *pointer;
    if (actor.state() == 24) return 0;
    const u16 hits = actor.wasHit();
    if (hits & 1) return read<u8>(actor.hitBy() + 6);
    if (!(hits & 2)) return 0;
    const s16 damage = damageOf(actor.base + 0x1758);
    return reaction == 2 ? damage * percent / 100 : damage;
}

}  // namespace

s16 game::damageTaken(Ptr<Actor> actor, s16 reaction) { return taken<125>(actor, reaction); }

namespace {

// Adds nothing.
s16 damageTakenBroken(Ptr<Actor> actor, s16 reaction) { return taken<100>(actor, reaction); }

}  // namespace

PORT(0x801431d4, damageTaken, damageTakenBroken)
