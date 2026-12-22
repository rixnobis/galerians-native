#include "ported.h"
#include "registry.h"

// 80143e74  void die(Actor* actor, unused, unused, u32 leftover)
//
// An actor is dead: its state at +185ch becomes 24, setHealth (80147bfch) gets -1, and the word at +694h of the scene, how many died, goes up by one.
// Unless bit 5 of the word at +1870h is set, or its animation is one of 6 to 9, it may bleed or burn before that: by the kind of the hit, the byte at +1758h, the library's 80184d00h starts the function 8014e318h, for kind 0 with the number of the actor * 8 + 1
// and the address of the actor's +400h, and for kind 5 with the number * 8 + 2 and the address of its +218h, the place of its part 1. For any other kind nothing.
// setHealth passes $a3 on, for actor 0 only: it is that address, or without the effect what this function was called with.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 lastAnimation>
void dieWith(Ptr<Actor> pointer, u32 leftover) {
    const Actor actor = *pointer;
    actor.state() = 24;
    const s16 animation = actor.animation();
    if (!(read<u32>(actor.base + 0x1870) & 0x20) && !(animation >= 6 && animation <= lastAnimation)) {
        const u8 kind = read<u8>(actor.base + 0x1758);
        if (kind == 0 || kind == 5) {
            leftover = actor.base + (kind ? 0x218 : 0x400);
            library::callInTask(0x8014e318, 0, (s16(actor.number()) * 8) | (kind ? 2 : 1), leftover);
        }
    }
    setHealth(pointer, 0xffff, 0, leftover);
    write<u32>(0x801af308 + 0x694, read<u32>(0x801af308 + 0x694) + 1);
}

}  // namespace

void game::die(Ptr<Actor> actor, u32, u32, u32 leftover) { dieWith<9>(actor, leftover); }

namespace {

// Forgets the last of the animations.
void dieBroken(Ptr<Actor> actor, u32, u32, u32 leftover) { dieWith<8>(actor, leftover); }

}  // namespace

PORT(0x80143e74, die, dieBroken)
