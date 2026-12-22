#include "ported.h"
#include "registry.h"

// 8011e798  s16 pickUpThing(Scene* scene, u32 number, s16 what)
//
// pickUp (8011f7b4h) with -1 for its third argument, which that one doesn't use, and what for the fourth, which there is only a leftover. Returns what it returns.
//
// Side effects: that one's.

using namespace game;

namespace {

s16 pickUpThing(u32 scene, u32 number, s16 what) { return pickUp(scene, number, 0xffffffff, what); }

// Picks up the next one.
s16 pickUpThingBroken(u32 scene, u32 number, s16 what) { return pickUp(scene, number + 1, 0xffffffff, what); }

}  // namespace

PORT(0x8011e798, pickUpThing, pickUpThingBroken)
