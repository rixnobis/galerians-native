#include "ported.h"
#include "registry.h"

// 80144084  void setFlag17OnAll()
//
// Sets bit 17 of the flags of the four actors at 801c1778h, whether they are in use or not. What the bit means is not known from here.
//
// 801440cc  void setFlag17(Actor* actor)
//
// Does it for one: the word at +1858h.
//
// Side effects: those words. Neither returns anything.

using namespace game;

void game::setFlag17(Ptr<Actor> actor) { (*actor).flags() |= 0x20000; }

namespace {

// Sets the bit below.
void setFlag17Broken(Ptr<Actor> actor) { (*actor).flags() |= 0x10000; }

}  // namespace

void game::setFlag17OnAll() {
    for (s32 i = 0; i < 4; i++) setFlag17(c_actors + i);
}

namespace {

// Leaves the player out.
void setFlag17OnAllBroken() {
    for (s32 i = 1; i < 4; i++) setFlag17(c_actors + i);
}

}  // namespace

PORT(0x801440cc, setFlag17, setFlag17Broken)
PORT(0x80144084, setFlag17OnAll, setFlag17OnAllBroken)
