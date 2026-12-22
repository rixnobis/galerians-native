#include "stills.h"
#include "registry.h"

// 8015de90  void showStill(Scene* scene, void* to)
//
// The task that shows a picture on the whole screen for a while, with a flash of white before and after it (runScreen, 8015ea7ch, starts it and waits). The picture is the file whose number is in the word at 801cb370h, of the archive at 801acea8h, and is read to the address given.
// Before that every actor gets bit 17 of its flags, and whether it had it goes to the four halfwords at 801cb350h; a frame later bit 7 of the word at +0ae8h of the scene is set, and what is on the screen is kept (keepPicture, 8015dd00h) and, after one more frame, put back into video memory as a picture of its own (restorePicture, 8015dd64h).
// startLoading (8011c39ch) reads the file, buildScreens (8015da60h) makes the primitives, and the word at 801cb3c0h counts the frames from there on.
// By steps, of which each frame does one, all in entry 0 of the ordering table: what brightens is a rectangle over everything, whose shade fadeQuad (8015ddb4h) changes, and the picture is two halves of 160 by 240, the right one with the columns from 32 on
//   0   the kept picture, 16 bits a pixel, from the pages (320, 0) and (448, 0), and brighter by 16. When that is 255, and the file is there, uploadPicture (8012890ch) puts it at (320, 256), with 256 colours at palette 31168, and it goes on
//   1   the picture, 8 bits a pixel, from the pages (320, 256) and (384, 256), palette GetClut(0, 487), and darker by 16; goes on at zero
//   2   only the picture; goes on when 91 frames have been counted
//   3   the picture, and brighter; at 255 the file of the room's zone, the byte at +11h of the scene, is read again (loadZone, 80123d80h), and it goes on
//   4   only the brightness, which stays. When the file is there bit 7 is cleared again, showZone (80123f14h) puts the room on the screen, and it goes on
//   5   darker; at zero every actor's bit 17 is as it was, and the task ends
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 frames>
void show(Ptr<Scene> scene, u32 to) {
    showForAWhile(scene, to, 0, 0, [] {}, [](u32 count) { return count >= frames; });
}

void showStill(Ptr<Scene> scene, u32 to) { show<91>(scene, to); }

// Goes on a frame earlier.
void showStillBroken(Ptr<Scene> scene, u32 to) { show<90>(scene, to); }

}  // namespace

PORT(0x8015de90, showStill, showStillBroken)
