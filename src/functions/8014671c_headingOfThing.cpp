#include "ported.h"
#include "registry.h"

// 8014671c  void headingOfThing(s16 which, u16* angle)
//
// Which way a thing faces, the halfword at +9f0h turnThing (80146674h) sets, goes to the address given.
//
// Side effects: that halfword. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 axis>
void heading(s16 which, Ptr<u16> angle) { *angle = c_things[which].angles()[axis]; }

void headingOfThing(s16 which, Ptr<u16> angle) { heading<0>(which, angle); }

// Around another axis.
void headingOfThingBroken(s16 which, Ptr<u16> angle) { heading<1>(which, angle); }

}  // namespace

PORT(0x8014671c, headingOfThing, headingOfThingBroken)
