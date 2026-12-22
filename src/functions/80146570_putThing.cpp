#include "ported.h"
#include "registry.h"

// 80146570  void putThing(s16 which, s16 x, s16 y, s16 z)
//
// Puts one of the things at 801c7ac0h, 2584 bytes each, at a place: the three words at +9cch, in 4096ths. The number isn't checked.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 one>
void put(s16 which, s16 x, s16 y, s16 z) {
    const Ptr<s32> place = c_things[which].place();
    place[0] = x * one;
    place[1] = y * one;
    place[2] = z * one;
}

void putThing(s16 which, s16 x, s16 y, s16 z) { put<4096>(which, x, y, z); }

void putThingBroken(s16 which, s16 x, s16 y, s16 z) { put<2048>(which, x, y, z); }

}  // namespace

PORT(0x80146570, putThing, putThingBroken)
