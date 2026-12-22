#include "ported.h"
#include "registry.h"

// 80143764  int isInSpecialAnimation(const Actor* actor)
//
// Returns 1 when the number of the actor's animation, the halfword at +72h, is one of a few: 91 or 92 for an actor of kind 6 (+4), 16, 17 or 18 for any
// other. 0 otherwise. What is special about them is not known from here.
//
// Side effects: none.

using namespace game;

s32 game::isInSpecialAnimation(Ptr<Actor> actor) {
    const u32 animation = (*actor).animation();
    return (*actor).kind() == 6 ? animation - 91 < 2 : animation - 16 < 3;
}

namespace {

// Leaves 18 out.
s32 isInSpecialAnimationBroken(Ptr<Actor> actor) {
    const u32 animation = (*actor).animation();
    return (*actor).kind() == 6 ? animation - 91 < 2 : animation - 16 < 2;
}

}  // namespace

PORT(0x80143764, isInSpecialAnimation, isInSpecialAnimationBroken)
