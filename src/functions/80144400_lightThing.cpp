#include "ported.h"
#include "registry.h"

// 80144400  void lightThing(const Thing* thing)
//
// Sets the three lights for a thing that isn't an actor, out of the lights at +1ch of the player, a structure placeLights (80144780h) describes, and by the same rules. The place both the distance and the direction are taken from is the thing's
// own, the three words at +9cch, which are 4096ths here and are shifted down, so rounded down and not toward zero.
//
// Side effects: the lights, by the library, and those of distance (80145240h). Returns nothing.

using namespace game;

namespace {

template <bool down>
void light(u32 thing) {
    const Stack stack(16);
    const Ptr<s32> place{stack.address()};
    for (s32 i = 0; i < 3; i++) {
        const s32 value = Thing{thing}.place()[i];
        place[i] = down ? value >> 12 : value / 4096;
    }
    placeLightsFrom(c_actors.address() + 0x1c, place, place);
}

}  // namespace

void game::lightThing(u32 thing) { light<true>(thing); }

namespace {

// Rounds toward zero.
void lightThingBroken(u32 thing) { light<false>(thing); }

}  // namespace

PORT(0x80144400, lightThing, lightThingBroken)
