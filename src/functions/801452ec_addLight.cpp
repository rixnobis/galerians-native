#include "ported.h"
#include "registry.h"

// 801452ec  void addLight(Actor* actor, const int* place, const u8* colour, s32 range)
//
// Lights an actor from a place, three words, with a colour, three bytes, for as long as the lights set up last, on top of what placeLights (80144780h) did. Does nothing when the place is further than the range from the one at +224h of the actor, by the distance (80145240h), or when bit 7 of the word at
// 801afdf0h is set.
// The colour is weaker by distance / range of each part. With one of the three lights off, the first such, that one gets it, and its direction is from the place at +218h of the actor to the light.
// With none, the one is taken over that has the lowest ratan2 of two differences: x and z of its direction, the opposite of the three halfwords in the list whose address is in the word at 801eb55ch, minus how far the actor is from the light in x, and for the other minus the actor's word at +21ch, the y, minus
// the light's z. That mix looks like a mistake in the original. Its new direction is its own plus the one to the light, and each part of its colour halfway between the new one and a sixteenth of the signed halfword the library has for it, from the address in the word at 801eb554h: three rows of three, a light to a
// column.
// Then the light is switched on.
//
// Side effects: the light, by the library. Returns nothing.

using namespace game;

namespace {

template <u32 depth>
void add(u32 actor, Ptr<s32> place, Ptr<u8> colour, s32 range) {
    s32 away;
    {
        const Stack stack(4);
        distance(place, Ptr<s32>(actor + 0x224), Ptr<s32>(stack.address()));
        away = read<s32>(stack.address());
    }
    if (range < away || read<u32>(0x801afdf0) & 0x80) return;
    const Ptr<s32> middle{actor + 0x218};
    s32 light = 0;
    while (light < 3 && library::isLightOn(light)) light++;
    const bool taken = light == 3;
    const auto direction = [](s32 which) { return Ptr<s16>(read<u32>(0x801eb55c) + which * 6); };
    if (taken) {
        s32 lowest = 5000;
        for (s32 i = 0; i < 3; i++) {
            const Ptr<s16> own = direction(i);
            const s32 angle = library::ratan2(-own[0] - (middle[0] - place[0]), -own[2] - (read<s32>(middle.address() + depth) - place[2]));
            if (angle >= lowest) continue;
            lowest = angle;
            light = i;
        }
    }
    s32 towards[3], parts[3];
    for (s32 k = 0; k < 3; k++) towards[k] = (taken ? direction(light)[k] : 0) + place[k] - middle[k];
    for (s32 k = 0; k < 3; k++) {
        parts[k] = colour[k] - (colour[k] ? divide(away * colour[k], range) : 0);
        if (taken) parts[k] = (parts[k] + (read<s16>(read<u32>(0x801eb554) + k * 6 + light * 2) >> 4)) / 2;
    }
    library::setLight(light, towards[0], towards[1], towards[2], parts[0], parts[1], parts[2]);
    library::switchLight(light, 1);
}

}  // namespace

void game::addLight(u32 actor, Ptr<s32> place, Ptr<u8> colour, s32 range) { add<4>(actor, place, colour, range); }

namespace {

// Compares z with z.
void addLightBroken(u32 actor, Ptr<s32> place, Ptr<u8> colour, s32 range) { add<8>(actor, place, colour, range); }

}  // namespace

PORT(0x801452ec, addLight, addLightBroken)
