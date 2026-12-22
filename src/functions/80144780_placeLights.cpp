#include "ported.h"
#include "registry.h"

// 80144780  void placeLights(Actor* actor, const Lights* lights)
//
// Sets the three lights for an actor, out of a structure with the place of each, three words 16 bytes apart, its colour, three bytes 4 apart from +30h on, its range, halfwords from +3ch on, and its kind, bytes from +42h on.
// Kind 16 is a light that is the same everywhere: the three words are the direction, and the colour is taken as it is. It is always on.
// Any other is one at a place. By the distance (80145240h) from it to the place at +224h of the actor it is off, when that is 0, or isn't below the range, or when bit 7 of the word at 801afdf0h is set. Else its direction is from the place at +218h of the actor to it, and its
// colour weaker by distance / range of each part. Kind 0 is on then; any other blinks: the kind's bits and the number of the frame (801e2282h) modulo 15 must have none in common for it to be off, and at least one for it to be on.
// What the colour is weakened by is kept from one light to the next where a part of the colour is zero, so that one becomes negative if an earlier light had it.
//
// Side effects: the lights, by the library. Returns nothing.

using namespace game;

namespace {

template <s32 cycle>
void set(u32 lights, Ptr<s32> from, Ptr<s32> middle) {
    const Stack stack(4);
    const Ptr<s32> found{stack.address()};
    *found = 0;
    s32 weaker[3] = {};
    for (s32 i = 0; i < 3; i++) {
        const Ptr<s32> place{lights + i * 16};
        const Ptr<u8> colour{lights + 0x30 + i * 4};
        const u8 kind = read<u8>(lights + 0x42 + i);
        if (kind == 16) {
            library::setLight(i, place[0], place[1], place[2], colour[0], colour[1], colour[2]);
            library::switchLight(i, 1);
            continue;
        }
        distance(place, from, found);
        const s32 away = *found;
        const s32 range = read<s16>(lights + 0x3c + i * 2);
        if (!away || away >= range || read<u32>(0x801afdf0) & 0x80) {
            library::switchLight(i, 0);
            continue;
        }
        for (s32 k = 0; k < 3; k++) {
            if (colour[k]) weaker[k] = divide(away * colour[k], range);
        }
        library::setLight(i, place[0] - middle[0], place[1] - middle[1], place[2] - middle[2], colour[0] - weaker[0], colour[1] - weaker[1], colour[2] - weaker[2]);
        library::switchLight(i, !kind || kind & read<u16>(0x801e2282) % cycle);
    }
}

}  // namespace

void game::placeLightsFrom(u32 lights, Ptr<s32> from, Ptr<s32> middle) { set<15>(lights, from, middle); }
void game::placeLights(u32 actor, u32 lights) { placeLightsFrom(lights, Ptr<s32>(actor + 0x224), Ptr<s32>(actor + 0x218)); }

namespace {

// Blinks in sixteens.
void placeLightsBroken(u32 actor, u32 lights) { set<16>(lights, Ptr<s32>(actor + 0x224), Ptr<s32>(actor + 0x218)); }

}  // namespace

PORT(0x80144780, placeLights, placeLightsBroken)
