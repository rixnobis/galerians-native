#include "ported.h"
#include "registry.h"

// 80122664  s32 isActive(const Actor* actor)
//
// Returns 1 when the actor has health, the signed halfword at +1824h above zero, none of bits 15, 26 and 28 of its flags is set, and its state at +185ch isn't 24. Otherwise 0.
// The name is for what that seems to be about: an actor that can do something.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 bits>
s32 active(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    return read<s16>(actor.base + 0x1824) > 0 && !(actor.flags() & bits) && actor.state() != 24;
}

}  // namespace

s32 game::isActive(Ptr<Actor> actor) { return active<0x14008000>(actor); }

namespace {

// Forgets bit 26.
s32 isActiveBroken(Ptr<Actor> actor) { return active<0x10008000>(actor); }

}  // namespace

PORT(0x80122664, isActive, isActiveBroken)
