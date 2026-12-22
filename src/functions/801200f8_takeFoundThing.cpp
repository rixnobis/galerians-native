#include "ported.h"
#include "registry.h"

// 801200f8  s16 takeFoundThing(Scene* scene, s32 which, u32 text, s16 how, u32 place)
//
// showFoundThing (8011e858h) with the list of things at 80190ed4h, and when that returns 1, addToList (8011f17ch) for number 2, really. Returns what the last of them does. The number is always the same: this is for one thing.
//
// Side effects: those of the two.
//
// No session has called it.

using namespace game;

namespace {

template <s16 number>
s16 take(u32 scene, s32 which, u32 text, s16 how, u32 place) {
    const s16 result = showFoundThing(scene, which, text, how, 0x80190ed4, place);
    return result == 1 ? s16(addToList(scene, number, 1)) : result;
}

s16 takeFoundThing(u32 scene, s32 which, u32 text, s16 how, u32 place) { return take<2>(scene, which, text, how, place); }

// Another thing.
s16 takeFoundThingBroken(u32 scene, s32 which, u32 text, s16 how, u32 place) { return take<3>(scene, which, text, how, place); }

}  // namespace

PORT(0x801200f8, takeFoundThing, takeFoundThingBroken)
