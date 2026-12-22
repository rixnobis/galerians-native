#include "ported.h"
#include "registry.h"

// 801256a8  void panBack(const Scene* scene, const Pan* pan)
//
// Takes back what panView (80125428h) did, over as many frames as the halfword at +20h of the structure says, one at least. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h).
// What is taken from the camera grows each frame by the halfword at +4 less what the one at +2 is divided by the number of frames, and what is taken from the picture by the one at +1ah less the one at +18h divided by it, along y or x by the first byte as there. So those at +4 and +1ah are per frame here.
// lookFrom (801885c8h) gets where the camera is from the zone, and where it looks from the words at +10h and +14h, less that; the pieces go to their places and the halfwords at +1ch and +1eh further, less that.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 later>
void back(u32 scene, u32 how) {
    const s16 frames = read<s16>(how + 32);
    const u16 pictureStep = read<u16>(how + 26) - read<s16>(how + 24) / frames, cameraStep = read<u16>(how + 4) - read<s16>(how + 2) / frames;
    u16 pictureX = 0, pictureY = 0;
    s16 cameraX = 0, cameraY = 0;
    s16 left = frames;
    do {
        if (read<u8>(how) == 'y') {
            pictureY += pictureStep;
            cameraY += cameraStep;
        } else {
            pictureX += pictureStep;
            cameraX += cameraStep;
        }
        const u32 zone = read<u32>(scene + 20) + read<u8>(scene + 17) * 20;
        const auto part = [&](u32 offset) { return s32(read<s16>(zone + offset)); };
        library::lookFrom(part(6), part(8), part(10), read<s32>(how + 16) - cameraX, read<s32>(how + 20) - cameraY, part(16), read<u16>(zone));
        for (u32 i = 0; i < 18; i++) {
            const u32 from = 0x801ae184 + i * 4;
            for (u32 buffer = 0; buffer < 2; buffer++) {
                const u32 piece = 0x801adc98 + i * 20 + buffer * 360;
                if (read<s16>(from) >= 320) write<u16>(from, read<u16>(from) - 320);
                write<u16>(piece + 8, read<u16>(from) + read<u16>(how + 28) - pictureX);
                write<u16>(piece + 10, read<u16>(from + 2) + read<u16>(how + 30) - pictureY + later);
            }
        }
        library::nextCall();
        left--;
    } while (left);
}

void panBack(u32 scene, u32 how) { back<0>(scene, how); }

// A line further down.
void panBackBroken(u32 scene, u32 how) { back<1>(scene, how); }

}  // namespace

PORT(0x801256a8, panBack, panBackBroken)
