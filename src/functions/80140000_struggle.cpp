#include "ported.h"
#include "registry.h"

// 80140000  void struggle(Actor* actor)
//
// Counts down how many times a button still has to be pressed, the halfword at +175ch of an actor, by the pad buttons at +181eh, those that went down. Any direction or face button (action 14 of isPressed, 80165cech) counts as one, and when there is one of the four face buttons
// among them it counts as two, however many there are. Whether or not something was pressed, a count below zero becomes zero.
//
// Side effects: the count. Returns nothing.

using namespace game;

namespace {

template <u32 strong>
void press(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    const u16 pressed = actor.pressed();
    u16 left = read<u16>(actor.base + 0x175c);
    if (u16(isPressed(14, pressed))) left -= pressed & strong ? 2 : 1;
    if (s16(left) < 0) left = 0;
    write<u16>(actor.base + 0x175c, left);
}

}  // namespace

void game::struggle(Ptr<Actor> actor) { press<0xf0>(actor); }

namespace {

// Counts triangle as a direction.
void struggleBroken(Ptr<Actor> actor) { press<0xe0>(actor); }

}  // namespace

PORT(0x80140000, struggle, struggleBroken)
