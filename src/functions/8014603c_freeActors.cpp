#include "ported.h"
#include "registry.h"

// 8014603c  void freeActors()
//
// Clears bit 27 of the word at +0ae8h of the scene at 801af308h, bit 17 of the flags of the four actors with clearFlag17OnAll (801440e0h), and bit 3 of those
// of the actors in use, the ones whose kind isn't -1. In between it calls resetCounter.
//
// 801251f4  void resetCounter()
//
// Zeroes the halfword at 801ae214h. What it counts is not known from here.
//
// Side effects: those. Neither returns anything.

using namespace game;

void game::resetCounter() { write<u16>(0x801ae214, 0); }

namespace {

// Sets it to one.
void resetCounterBroken() { write<u16>(0x801ae214, 1); }

template <bool all>
void release() {
    (*c_scene).flags() &= ~0x08000000u;
    clearFlag17OnAll();
    resetCounter();
    for (s32 i = 0; i < 4; i++) {
        const Actor actor = c_actors[i];
        if (all || actor.kind() != -1) actor.flags() &= ~8u;
    }
}

}  // namespace

void game::freeActors() { release<false>(); }

namespace {

// Does it to the ones not in use as well.
void freeActorsBroken() { release<true>(); }

}  // namespace

PORT(0x801251f4, resetCounter, resetCounterBroken)
PORT(0x8014603c, freeActors, freeActorsBroken)
