#include "effects.h"
#include "registry.h"

// 80124664  void shakeCamera(Scene* scene, s32 frames)
//
// Has the camera and the picture behind the room jump up and down, less and less, for one frame less than given. Runs next to a task, started by startEffect (80124624h), a frame at a time (80184f24h).
// How far is one of ten words at 8011a478h, 0, 0, 1, -1, 2, -2, 4, -4, 5 and -5, taken backward, from the number before the frames given down to 1: the halfword at 801adc86h. More frames than there are words take what is behind them.
// The camera is pointed with lookFrom (801885c8h) by the record of the zone, 20 bytes in the list at +14h of the scene, as setCamera (8012391ch) has it, with that added to both heights. The 18 pieces of the picture, whose places are pairs of halfwords at 801ae184h, are put there, that much lower, in their primitives, 20 bytes each at 801adc98h, at +8, and another 360 bytes further on
// for the other frame buffer. A piece at 320 or more to the right is one for the second page, and has 320 taken off its place for good; I think that is what brings those back to the screen.
// At the end setCamera, and the pieces are where they belong.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void movePieces(s16 down) {
    for (s32 i = 0; i < 18; i++) {
        const Ptr<s16> place{0x801ae184u + i * 4};
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 piece = 0x801adc98 + i * 20 + buffer * 360;
            if (place[0] >= 320) write<s16>(place.address(), place[0] - 320);
            write<u16>(piece + 8, place[0]);
            write<u16>(piece + 10, place[1] + down);
        }
    }
}

template <s32 last>
void shake(Ptr<Scene> pointer, s32 frames) {
    const Scene scene = *pointer;
    const Ref<s16> way{0x801adc86};
    for (s32 i = frames - 1;;) {
        write<u16>(way.address(), read<u16>(0x8011a478 + i * 4));
        const u32 record = scene.zoneData() + scene.zone() * 20;
        const Ptr<s16> numbers{record + 6};
        library::lookFrom(numbers[0], numbers[1] + way, numbers[2], numbers[3], numbers[4] + way, numbers[5], read<u16>(record));
        movePieces(way);
        library::nextCall();
        if (--i == last) break;
    }
    setCamera();
    movePieces(0);
}

void shakeCamera(Ptr<Scene> scene, s32 frames) { shake<0>(scene, frames); }

// Shakes for a frame more.
void shakeCameraBroken(Ptr<Scene> scene, s32 frames) { shake<-1>(scene, frames); }

}  // namespace

PORT(0x80124664, shakeCamera, shakeCameraBroken)
