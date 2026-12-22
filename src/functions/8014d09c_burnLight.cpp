#include "ported.h"
#include "registry.h"

// 8014d09c  void burnLight(const Scene* scene, Actor* actor, s16 slot)
//
// The light of a fire on an actor, for one of the slots attach (80144ff8h) fills; it is called by address, as what is attached there. Each actor has 8 records of 16 bytes at 801cad60h, by its number, the halfword at +0: the place of the light in three words, a step in the halfword at +0ch and a time in the one at +0eh. Which actor it is that
// burns is in a halfword for each slot at 801caf60h, 8 for each actor.
// The light is addLight (801452ech), with a range of 2000, and its colour comes from a list of 4 bytes a step: three for the colour, and one that is 1 behind the last step.
//   time under 300   the actor burns, as long as the halfword at +1786h of the one that does is above zero. The list is the one at 80193270h. At its end it starts again, and the time goes up by one, but not with bit 10 of the word at +0ae8h of the scene set. When it doesn't burn any more the time becomes 300 and the step 0, and on with
//                    what is next right away
//   1000             it is over: detach (801450c0h)
//   others           the fire goes out: the list at 80193298h, once. At its end the time becomes 1000
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 range>
void burn(u32 scene, u32 actor, s16 slot) {
    const s16 number = read<s16>(actor);
    const u32 record = 0x801cad60 + number * 128 + slot * 16;
    s16 time = read<s16>(record + 14), step = read<s16>(record + 12);
    const auto light = [&](u32 list) {
        addLight(actor, Ptr<s32>(record), Ptr<u8>(list + step * 4), range);
        step++;
        return read<u8>(list + step * 4 + 3) == 1;
    };
    const auto keep = [&] { write<u32>(record + 12, u32(time) << 16 | u32(s32(step))); };
    if (time < 300) {
        const s16 burning = read<s16>(0x801caf60 + number * 16 + slot * 2);
        if (read<s16>(c_actors[burning].base + 0x1786) > 0) {
            if (light(0x80193270)) {
                step = 0;
                if (!(read<u32>(scene + 0xae8) & 0x400)) time++;
            }
            keep();
            return;
        }
        step = 0;
        time = 300;
    }
    if (time == 1000) {
        detach(Ptr<u8>(actor), slot);
        return;
    }
    if (light(0x80193298)) time = 1000;
    keep();
}

void burnLight(u32 scene, u32 actor, s16 slot) { burn<2000>(scene, actor, slot); }

// Reaches less far.
void burnLightBroken(u32 scene, u32 actor, s16 slot) { burn<1000>(scene, actor, slot); }

}  // namespace

PORT(0x8014d09c, burnLight, burnLightBroken)
