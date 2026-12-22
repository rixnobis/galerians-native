#include "ported.h"
#include "registry.h"

// 801440e0  void clearFlag17OnAll()
//
// The opposite of setFlag17OnAll (80144084h): clears bit 17 of the flags of the four actors at 801c1778h.
//
// 80144128  void clearFlag17(Actor* actor)
//
// Does it for one: the word at +1858h.
//
// Side effects: those words. Neither returns anything.

using namespace game;

void game::clearFlag17(Ptr<Actor> actor) { (*actor).flags() &= ~0x20000u; }

namespace {

// Toggles it.
void clearFlag17Broken(Ptr<Actor> actor) { (*actor).flags() = (*actor).flags() ^ 0x20000; }

}  // namespace

void game::clearFlag17OnAll() {
    for (s32 i = 0; i < 4; i++) clearFlag17(c_actors + i);
}

namespace {

// Misses the last one.
void clearFlag17OnAllBroken() {
    for (s32 i = 0; i < 3; i++) clearFlag17(c_actors + i);
}

}  // namespace

PORT(0x80144128, clearFlag17, clearFlag17Broken)
PORT(0x801440e0, clearFlag17OnAll, clearFlag17OnAllBroken)
