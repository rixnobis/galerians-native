#include "ported.h"
#include "registry.h"

// 80144bb0  void lightActorsNear(const Actor* actor, s16 part, s32 range)
//
// A part of an actor gives light to all four actors, the one itself among them: the place in the matrix of the part, the three words at +9ch of it, 244 bytes each from +88h on. For each actor bit 16 of its flags is cleared. When it exists, its kind not -1, its part 1, by the three words at +0a8h of that, is nearer than the range on the floor (distance, 80145240h) but not at the very place, and bit 7 of the word at +0ae8h of the scene isn't
// set, the bit is set again, and the library's light 0 is made and switched on: from the place, less that of the actor, the three words at +218h, and grey, 127 less the part of 127 that the distance is of the range.
// There is one light 0 for all of them, so each time the one before is gone. The range isn't checked.
//
// Side effects: those, and the library's. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 brightest>
void light(u32 actor, s16 part, s32 range) {
    s32 from[3];
    for (u32 k = 0; k < 3; k++) from[k] = read<s32>(actor + 0x124 + part * 244 + k * 4);
    const Stack stack(24);
    const Ptr<s32> place{stack.address()}, far{stack.address() + 16};
    for (u32 k = 0; k < 3; k++) place[k] = from[k];
    for (s32 i = 0; i < 4; i++) {
        const Actor lit = c_actors[i];
        lit.flags() &= ~0x10000u;
        if (lit.kind() == -1) continue;
        const s32 away = distance(place, Ptr<s32>(lit.base + 0x224), far);
        if (!away || away >= range || read<u32>(c_scene.address() + 0xae8) & 0x80) continue;
        lit.flags() |= 0x10000;
        const u8 grey = brightest - divide(away * brightest, range);
        const Ptr<s32> middle{lit.base + 0x218};
        library::setLight(0, from[0] - middle[0], from[1] - middle[1], from[2] - middle[2], grey, grey, grey);
        library::switchLight(0, 1);
    }
}

void lightActorsNear(u32 actor, s16 part, s32 range) { light<127>(actor, part, range); }

// Not as bright.
void lightActorsNearBroken(u32 actor, s16 part, s32 range) { light<126>(actor, part, range); }

}  // namespace

PORT(0x80144bb0, lightActorsNear, lightActorsNearBroken)
