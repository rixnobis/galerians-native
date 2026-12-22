#include "ported.h"
#include "registry.h"

// 801466e4  void rollThing(s16 which, u16 angle)
//
// turnThing (80146674h) for the halfword at +9f4h: the angle around z in placeThing (80146c08h).
//
// Side effects: that halfword. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 axis>
void turn(s16 which, u16 angle) { c_things[which].angles()[axis] = angle; }

void rollThing(s16 which, u16 angle) { turn<2>(which, angle); }

// Around another axis.
void rollThingBroken(s16 which, u16 angle) { turn<1>(which, angle); }

}  // namespace

PORT(0x801466e4, rollThing, rollThingBroken)
