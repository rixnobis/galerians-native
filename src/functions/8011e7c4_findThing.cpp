#include "ported.h"
#include "registry.h"

// 8011e7c4  s32 findThing(Scene* scene, s32 which, u32 text, s16 how, const Place* place)
//
// Shows a thing the player found, with showFoundThing (8011e858h) and the list of all things at 80190ed4h, and then the player has it: when that returned 1, which it always does, addItem (80134a9ch) gets the scene and which one it is.
// Nothing in the executable calls it, so the code of a room does.
//
// Side effects: those. Returns what showFoundThing returned.

using namespace game;

namespace {

template <s32 taken>
s32 find(u32 scene, s32 which, u32 text, s16 how, u32 place) {
    const s16 result = showFoundThing(scene, which, text, how, 0x80190ed4, place);
    if (result == taken) addItem(scene, which);
    return result;
}

s32 findThing(u32 scene, s32 which, u32 text, s16 how, u32 place) { return find<1>(scene, which, text, how, place); }

// Shows it, and the player doesn't get it.
s32 findThingBroken(u32 scene, s32 which, u32 text, s16 how, u32 place) { return find<0>(scene, which, text, how, place); }

}  // namespace

PORT(0x8011e7c4, findThing, findThingBroken)
