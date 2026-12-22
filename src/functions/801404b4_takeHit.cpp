#include "ported.h"
#include "registry.h"

// 801404b4  s32 takeHit(Actor* actor, unused, unused, u32 leftover)
//
// What an actor does first in every state it can be hit in: looks whether it was, by the halfword at +176eh, and if so works out what that costs with damageTaken (801431d4h) and has it react with react (80142e00h). Returns 1 when that does, and then the state isn't gone on with, and 0 without a hit.
// For the player's kind, 0, there is no hit while the word at 801912c4h isn't zero.
// A hit ends the turn that is left, the halfword at +1818h, and clears bit 14 of the flags, the action useAtPlace (8013d98ch) is in the middle of. An actor of kind 6 in state 12 that is hit from afar, bit 1 at +176eh, by a hit of kind 1 goes to state 11 instead of anything else, and the result is 0.
// damageTaken and react both get a second argument this function never gives a value: it is a variable the original forgot to set, kept in $s0, so what goes in is the low half of whatever the caller has there. With 2 the damage would be a quarter higher. The callers looked at all have the address of the actor in it, which can't be 2.
// react passes on $a3: what this had, or, for a hit from afar of kind 0 or 9, the sign of its charge at +175ah, 0 or -1, which damageOf (80143290h) leaves there.
//
// Side effects: those.

using namespace game;

namespace {

template <bool stops>
s32 take(u32 base, u32 s0, u32 a3) {
    const Actor actor{base};
    if (actor.kind() == 0 && read<u32>(0x801912c4)) return 0;
    const u16 hits = actor.wasHit();
    if (!hits) return 0;
    if (stops) write<u16>(base + 0x1818, 0);
    actor.flags() &= ~0x4000u;
    const u8 kind = read<u8>(base + 0x1758);
    if (actor.kind() == 6 && actor.state() == 12 && kind == 1 && hits & 2) {
        actor.state() = 11;
        return 0;
    }
    const s16 damage = damageTaken(Ptr<Actor>(base), s0);
    if (actor.state() != 24 && !(hits & 1) && hits & 2 && (kind == 0 || kind == 9)) a3 = read<s16>(base + 0x175a) < 0 ? -1 : 0;
    return react(base, s0, damage, a3) != 0;
}

}  // namespace

s32 game::takeHitWith(u32 actor, u32 s0, u32 a3) { return take<true>(actor, s0, a3); }

namespace {

s32 takeHit(u32 actor, u32, u32, u32 leftover) { return takeHitWith(actor, leftoverS0(), leftover); }

// Goes on turning.
s32 takeHitBroken(u32 actor, u32, u32, u32 leftover) { return take<false>(actor, leftoverS0(), leftover); }

}  // namespace

PORT(0x801404b4, takeHit, takeHitBroken)
