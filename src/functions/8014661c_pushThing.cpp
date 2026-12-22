#include "ported.h"
#include "registry.h"

// 8014661c  void pushThing(s16 which, s16 x, s16 y, s16 z)
//
// putThing (80146570h) for the three words at +9d8h, which runThing (80146a6ch) clears every frame: how far one of the things at 801c7ac0h moves, in 4096ths. The number isn't checked.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 one>
void push(s16 which, s16 x, s16 y, s16 z) {
    const Ptr<s32> way = c_things[which].push();
    way[0] = x * one;
    way[1] = y * one;
    way[2] = z * one;
}

void pushThing(s16 which, s16 x, s16 y, s16 z) { push<4096>(which, x, y, z); }
void pushThingBroken(s16 which, s16 x, s16 y, s16 z) { push<2048>(which, x, y, z); }

}  // namespace

PORT(0x8014661c, pushThing, pushThingBroken)
