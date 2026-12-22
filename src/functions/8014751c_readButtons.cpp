#include "ported.h"
#include "registry.h"

// 8014751c  void readButtons(History* history, Actor* actor)
//
// Notes the state of the pad, the halfword at 801ac8d8h, in the history of buttons (see skipToChange, 80147640h) and works out what an actor is told
// about it. The history is written from its end to its start: the entry after the position is the state of last time, that after 31 being 0.
// When the history has a count, it is a jump back instead: skipToChange moves the position, and what is written there is what it holds already
// (or the pad when nothing was found); the count goes back to zero. The position isn't moved here otherwise.
// When inputMode returns 255 and the actor's halfword at +0 is zero, the actor gets the buttons held at +181ch, those that were not held last
// time at +181eh, and those that no longer are at +1820h. With another mode it gets zeros. An actor whose halfword isn't zero keeps what it has.
//
// 8011ce38  s16 inputMode()
//
// Returns the signed halfword at 801acc42h. What it counts is not known; 255 is when the player is in control.
//
// Side effects: the entry at the position, the position, the count, and those three halfwords.

using namespace game;

namespace {

template <bool skips>
void readPad(Ptr<History> pointer, Ptr<Actor> target) {
    const History history = *pointer;
    const Actor actor = *target;
    const Ptr<u16> entries = history.entries();
    u16 buttons = read<u16>(0x801ac8d8);
    if (history.count()) {
        if (skips && s16(skipToChange(pointer))) buttons = entries[history.position()];
        history.count() = 0;
    }
    entries[history.position()] = buttons;
    const u16 before = entries[(history.position() + 1) % 32];
    if (inputMode() != 255) {
        actor.held() = 0;
        actor.pressed() = 0;
        actor.released() = 0;
        return;
    }
    if (read<s16>(actor.base)) return;
    const u16 now = entries[history.position()];
    actor.held() = now;
    actor.pressed() = now & ~before;
    actor.released() = ~now & before;
}

}  // namespace

s16 game::inputMode() { return read<s16>(0x801acc42); }

namespace {

// Only looks at the low byte.
s16 inputModeBroken() { return read<u8>(0x801acc42); }

}  // namespace

void game::readButtons(Ptr<History> history, Ptr<Actor> actor) { readPad<true>(history, actor); }

namespace {

// Drops the count without jumping back.
void readButtonsBroken(Ptr<History> history, Ptr<Actor> actor) { readPad<false>(history, actor); }

}  // namespace

PORT(0x8011ce38, inputMode, inputModeBroken)
PORT(0x8014751c, readButtons, readButtonsBroken)
