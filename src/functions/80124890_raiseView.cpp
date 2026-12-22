#include "ported.h"
#include "registry.h"

// 80124890  void raiseView(const Scene* scene, s16 up)
//
// Moves the picture of the room and the camera by the same amount, up or down: a step of shakeCamera (80124664h) by itself.
// The halfword at 801adc86h becomes the amount. lookFrom (801885c8h) gets the camera of the zone in the byte at +11h, 20 bytes in the list at +14h of the scene, with the amount added to both heights. The pieces of the picture that are drawn over the actors, 18 for each frame buffer, 20 bytes each from 801adc98h on, go where the halfwords at 801ae184h say, x and y for each of the 18, with that halfword added to y; an x of 320 or more loses 320 there.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 wide>
void raise(u32 scene, s16 up) {
    const Ref<u16> way{0x801adc86};
    write<u16>(way.address(), up);
    const u32 camera = read<u32>(scene + 20) + read<u8>(scene + 17) * 20;
    const auto part = [&](u32 offset) { return s32(read<s16>(camera + offset)); };
    library::lookFrom(part(6), part(8) + up, part(10), part(12), part(14) + up, part(16), read<u16>(camera));
    for (u32 i = 0; i < 18; i++) {
        const u32 from = 0x801ae184 + i * 4;
        for (u32 buffer = 0; buffer < 2; buffer++) {
            const u32 piece = 0x801adc98 + i * 20 + buffer * 360;
            if (read<s16>(from) >= wide) write<u16>(from, read<u16>(from) - 320);
            write<u16>(piece + 8, read<u16>(from));
            write<u16>(piece + 10, read<u16>(from + 2) + way);
        }
    }
}

void raiseView(u32 scene, s16 up) { raise<320>(scene, up); }

// Leaves an x of exactly 320.
void raiseViewBroken(u32 scene, s16 up) { raise<321>(scene, up); }

}  // namespace

PORT(0x80124890, raiseView, raiseViewBroken)
