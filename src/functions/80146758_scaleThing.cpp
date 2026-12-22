#include "ported.h"
#include "registry.h"

// 80146758  void scaleThing(s16 which, u32 percent)
//
// Sets the word at +998h of one of the things at 801c7ac0h, 2584 bytes each: its size in percent, by what placeThing (80146c08h) does with it.
//
// Side effects: that word. Returns nothing.

using namespace game;

namespace {

void scaleThing(s16 which, u32 percent) { c_things[which].scale() = percent; }

// Keeps 16 bits.
void scaleThingBroken(s16 which, u32 percent) { c_things[which].scale() = u16(percent); }

}  // namespace

PORT(0x80146758, scaleThing, scaleThingBroken)
