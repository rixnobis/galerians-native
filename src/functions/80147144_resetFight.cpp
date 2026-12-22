#include "ported.h"
#include "registry.h"

// 80147144  void resetFight(Scene* scene)
//
// What the actors know of each other and of the buttons, from nothing: calls clearWord, see below, empties the history of buttons (80147640h) at +0aa0h of the scene, all 32 entries, the position and the count, and
// sets the four entries measureActors (80147700h) fills in for each actor: the distance 7fffffffh, the direction 0, and the halfword at +0, that says whether the other one is there, -1 in those
// of the player and 0 in those of the others. Zeroes the halfword at 801cad40h as well, by which setHealth (80147bfch) knows the player's death has begun.
//
// 8014712c  void clearWord()
//
// Zeroes the word at 801cad3ch.
//
// Side effects: those. Neither returns anything.

using namespace game;

namespace {

void clearWord() { write<u32>(0x801cad3c, 0); }

// Only half of it.
void clearWordBroken() { write<u16>(0x801cad3c, 0); }

template <bool playerSeesNobody>
void reset(u32 scene) {
    clearWord();
    const History history = *Ptr<History>(scene + 0xaa0);
    for (s32 i = 0; i < 32; i++) history.entries()[i] = 0;
    history.position() = 0;
    history.count() = 0;
    for (s32 n = 0; n < 4; n++) {
        for (s32 i = 0; i < 4; i++) {
            const u32 entry = (c_actors + n).address() + 0x1790 + i * 8;
            write<u32>(entry + 4, 0x7fffffff);
            write<u16>(entry + 2, 0);
            write<u16>(entry, playerSeesNobody && n == 0 ? 0xffff : 0);
        }
    }
    write<u16>(0x801cad40, 0);
}

}  // namespace

void game::resetFight(u32 scene) { reset<true>(scene); }

namespace {

// Treats the player like the others.
void resetFightBroken(u32 scene) { reset<false>(scene); }

}  // namespace

PORT(0x8014712c, clearWord, clearWordBroken)
PORT(0x80147144, resetFight, resetFightBroken)
