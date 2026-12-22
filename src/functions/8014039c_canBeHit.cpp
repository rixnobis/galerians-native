#include "ported.h"
#include "registry.h"

// 8014039c  s32 canBeHit(const Actor* actor)
//
// Returns 0 for an actor a hit does nothing to, else 1. The reasons for 0, in the order they are looked at:
//   its state is of the class -1 or 0 of stateClass (801402ach), or the state is 24, which is one of those anyway
//   bit 7 of the flags at +62h of its animation frame is set
//   bit 10 of the scene's word at +0ae8h is set: a menu or an event has stopped the game
//   its health at +1824h isn't above zero
//   its state is 11
//   its animation is 14 or 15, or 20 to 25
//   the byte at +1758h is 3 and the state is 11, 12 or 14, of which only 12 is news
//   it is of kind 1, or it is the player's kind, 0, and the word at 801912c4h isn't zero
// The name is from its one caller, that goes on to hurt it.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 lastAnimation>
s32 test(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    if (stateClass(pointer) <= 0) return 0;
    if ((*actor.frame()).flags() & 0x80) return 0;
    if ((*c_scene).flags() & 0x400) return 0;
    const u16 state = actor.state(), animation = actor.animation();
    if (state == 24 || read<s16>(actor.base + 0x1824) <= 0 || state == 11) return 0;
    if (animation == 14 || animation == 15) return 0;
    if (animation >= 20 && animation <= lastAnimation) return 0;
    if (read<u8>(actor.base + 0x1758) == 3 && (state == 11 || state == 12 || state == 14)) return 0;
    if (actor.kind() == 0 && read<u32>(0x801912c4)) return 0;
    return actor.kind() != 1;
}

}  // namespace

s32 game::canBeHit(Ptr<Actor> actor) { return test<25>(actor); }

namespace {

// Leaves out the last of the animations.
s32 canBeHitBroken(Ptr<Actor> actor) { return test<24>(actor); }

}  // namespace

PORT(0x8014039c, canBeHit, canBeHitBroken)
