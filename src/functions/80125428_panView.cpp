#include "ported.h"
#include "registry.h"

// 80125428  void panView(Pan* pan)
//
// Moves the room's picture and the camera together, for a picture that is larger than the screen. The structure says how: along y when its first byte is the letter y, and else along x; the camera by the halfword at +4 less the one at +2, and the picture by the one at +1ah less the one at +18h.
// lookFrom (801885c8h) gets the camera of the zone in the byte at 801af319h, 20 bytes in the list at the address at 801af31ch, with that added to where it looks but not to where it is. The pieces that are drawn over the actors go to their places, as in raiseView (80124890h), and that further.
// What panBack (801256a8h) needs is written into the structure: the place of the camera and where it looks, x and y of each, all with that added, in the words from +8 on, and how far the picture went, for x and y, in the halfwords at +1ch and +1eh.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <char upward>
void pan(u32 how) {
    const u16 picture = read<u16>(how + 26) - read<u16>(how + 24);
    const s16 camera = read<u16>(how + 4) - read<u16>(how + 2);
    const bool isY = read<u8>(how) == upward;
    const u16 pictureX = isY ? 0 : picture, pictureY = isY ? picture : 0;
    const s16 cameraX = isY ? 0 : camera, cameraY = isY ? camera : 0;
    const u32 scene = 0x801af308, zone = read<u32>(scene + 20) + read<u8>(scene + 17) * 20;
    const auto part = [&](u32 offset) { return s32(read<s16>(zone + offset)); };
    library::lookFrom(part(6), part(8), part(10), part(12) + cameraX, part(14) + cameraY, part(16), read<u16>(zone));
    for (u32 i = 0; i < 18; i++) {
        const u32 from = 0x801ae184 + i * 4;
        for (u32 buffer = 0; buffer < 2; buffer++) {
            const u32 piece = 0x801adc98 + i * 20 + buffer * 360;
            if (read<s16>(from) >= 320) write<u16>(from, read<u16>(from) - 320);
            write<u16>(piece + 8, read<u16>(from) + pictureX);
            write<u16>(piece + 10, read<u16>(from + 2) + pictureY);
        }
    }
    write<s32>(how + 8, part(6) + cameraX);
    write<s32>(how + 12, part(8) + cameraY);
    write<s32>(how + 16, part(12) + cameraX);
    write<s32>(how + 20, part(14) + cameraY);
    write<u16>(how + 28, pictureX);
    write<u16>(how + 30, pictureY);
}

void panView(u32 how) { pan<'y'>(how); }

// Another letter.
void panViewBroken(u32 how) { pan<'x'>(how); }

}  // namespace

PORT(0x80125428, panView, panViewBroken)
