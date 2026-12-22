#include "ported.h"
#include "registry.h"

// 801434f4  void hurtAndTurn(Actor* actor, s16 amount, s16 always, u32 leftover)
//
// hurt (80143fcch), and then the actor faces where the hit came from: its heading at +1814h becomes that of the one who hit, at +1772h, and half a turn.
// When the third argument isn't above zero there are ones that don't turn: the kinds 0, 9, 13, 14, 31 and 36, and any that was hit by one of the kinds 4, 5, 9 and 10, the byte at +1758h.
// hurt gets $a3 as it was here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 lastOfTwo>
bool turns(const Actor& actor) {
    const s16 kind = actor.kind();
    if (kind == 0 || kind == 36 || (kind >= 13 && kind <= lastOfTwo) || kind == 9 || kind == 31) return false;
    const u8 hit = read<u8>(actor.base + 0x1758);
    return hit != 10 && hit != 9 && hit != 4 && hit != 5;
}

template <s32 lastOfTwo>
void hurtThenTurn(Ptr<Actor> pointer, s16 amount, s16 always, u32 leftover) {
    hurt(pointer, amount, u32(s32(always)), leftover);
    const Actor actor = *pointer;
    if (always > 0 || turns<lastOfTwo>(actor)) write<u16>(actor.base + 0x1814, (actor.hitDirection() + 2048) & 0xfff);
}

}  // namespace

void game::hurtAndTurn(Ptr<Actor> actor, s16 amount, s16 always, u32 leftover) { hurtThenTurn<14>(actor, amount, always, leftover); }

namespace {

// Turns kind 14.
void hurtAndTurnBroken(Ptr<Actor> actor, s16 amount, s16 always, u32 leftover) { hurtThenTurn<13>(actor, amount, always, leftover); }

}  // namespace

PORT(0x801434f4, hurtAndTurn, hurtAndTurnBroken)
