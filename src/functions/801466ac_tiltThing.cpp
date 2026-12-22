#include "ported.h"
#include "registry.h"

// 801466ac  void tiltThing(s16 which, u16 angle)
//
// turnThing (80146674h) for the halfword at +9f2h: the angle around x in placeThing (80146c08h).
//
// Side effects: that halfword. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 axis>
void turn(s16 which, u16 angle) { c_things[which].angles()[axis] = angle; }

void tiltThing(s16 which, u16 angle) { turn<1>(which, angle); }

// Around another axis.
void tiltThingBroken(s16 which, u16 angle) { turn<0>(which, angle); }

}  // namespace

PORT(0x801466ac, tiltThing, tiltThingBroken)
