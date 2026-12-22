#include "ported.h"
#include "registry.h"

// 8011f74c  void leavePicture(Scene* scene, s16 comesBack)
//
// What comes after a screen that was shown instead of the room, when the second argument is 1, and otherwise nothing: freeActors (8014603ch), a fade to 255 (startFade, 8011cdach, with -1 step and 1), bit 7 of the word at +0ae8h of the scene is cleared, and showZone (80123f14h) with the zone in the byte at +11h and 1, so
// without its shades being read.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 isLoaded>
void leave(u32 scene, s16 comesBack) {
    if (comesBack != 1) return;
    freeActors();
    startFade(255, -1, 1);
    write<u32>(scene + 0xae8, read<u32>(scene + 0xae8) & ~0x80u);
    showZone(scene, read<u8>(scene + 0x11), isLoaded);
}

}  // namespace

void game::leavePicture(u32 scene, s16 comesBack) { leave<1>(scene, comesBack); }

namespace {

// Has the shades read again.
void leavePictureBroken(u32 scene, s16 comesBack) { leave<0>(scene, comesBack); }

}  // namespace

PORT(0x8011f74c, leavePicture, leavePictureBroken)
