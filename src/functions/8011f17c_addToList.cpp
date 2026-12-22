#include "ported.h"
#include "registry.h"

// 8011f17c  s32 addToList(Scene* scene, s16 number, s16 really)
//
// Puts a number into the list of twelve halfwords at +7f8h of the scene, which is the one choose (80138018h) takes from; -1 is an empty place. When the last place isn't empty the result is 0 and nothing happens. Otherwise it is 1, and with the third argument not zero the number goes in: in front of
// the first entry with the same number, so that equal ones stay together, or behind the last entry. Up to there and from there on the entries stay in order, up to the first -1 or, behind the new one, the first 99, and the rest becomes -1.
//
// Side effects: the list.

using namespace game;

namespace {

template <s16 stop>
s32 add(u32 scene, s16 number, s16 really) {
    const Ptr<s16> list{scene + 0x7f8};
    if (list[11] != -1) return 0;
    if (!really) return 1;
    s16 out[12];
    s16 wanted = number;
    bool done = false;
    s32 from = 0;
    for (s32 i = 0; i < 12; i++) {
        const s16 entry = list[from];
        if (entry != wanted && entry != -1) {
            out[i] = entry;
            from++;
        } else if (!done) {
            out[i] = number;
            wanted = stop;
            done = true;
        } else {
            out[i] = -1;
        }
    }
    for (s32 i = 0; i < 12; i++) list[i] = out[i];
    return 1;
}

}  // namespace

s32 game::addToList(u32 scene, s16 number, s16 really) { return add<99>(scene, number, really); }

namespace {

// Stops at another number.
s32 addToListBroken(u32 scene, s16 number, s16 really) { return add<3>(scene, number, really); }

}  // namespace

PORT(0x8011f17c, addToList, addToListBroken)
