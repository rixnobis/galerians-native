#include "ported.h"
#include "registry.h"

// 8014006c  void leaveState(Actor* actor)
//
// Makes the state at +185ch of an actor 0 when bit 1 of its flags is set.
//
// Side effects: the state. Returns nothing.

using namespace game;

namespace {

template <u32 bit>
void leave(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    if (actor.flags() & bit) actor.state() = 0;
}

}  // namespace

void game::leaveState(Ptr<Actor> actor) { leave<2>(actor); }

namespace {

// Looks at the next bit.
void leaveStateBroken(Ptr<Actor> actor) { leave<4>(actor); }

}  // namespace

PORT(0x8014006c, leaveState, leaveStateBroken)
