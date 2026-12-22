#include "ported.h"
#include "registry.h"

// 80146674  void turnThing(s16 which, s16 angle)
//
// Sets the halfword at +9f0h of one of the things at 801c7ac0h, 2584 bytes each: which way it faces, the angle around y in placeThing (80146c08h).
//
// Side effects: that halfword. Returns nothing.

using namespace game;

namespace {

template <s32 axis>
void turn(s16 which, s16 angle) { c_things[which].angles()[axis] = angle; }

void turnThing(s16 which, s16 angle) { turn<0>(which, angle); }

// Around another axis.
void turnThingBroken(s16 which, s16 angle) { turn<1>(which, angle); }

}  // namespace

PORT(0x80146674, turnThing, turnThingBroken)
