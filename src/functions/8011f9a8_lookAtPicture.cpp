#include "ported.h"
#include "registry.h"

// 8011f9a8  s32 lookAtPicture(Scene* scene, u32 number, s32 text, s16 comesBack)
//
// Shows a picture instead of the room until the player has seen enough, and takes as many frames as that needs (nextFrame, 8018539ch). By steps, of which each frame does one, and goes on to the next when it says so:
//   0  goes on
//   1  starts to read the picture, by its number, from the archive at 801acea8h to the address in the word at 80191318h (startLoading, 8011c39ch), and goes on
//   2  when it is there, by sceneState (8011c38ch): a fade to 0 without steps (startFade, 8011cdach), one more frame, bits 7 and 11 of the word at +0ae8h of the scene, setUpPicture (8011f64ch), and goes on
//   3  a fade to 255 with -1, the file of the room's zone, the byte at +11h, is read again (loadZone, 80123d80h), and goes on
//   4  when the screen is as bright as 255, by inputMode (8011ce38h): asks for the text, unless it is -1, with bit 2 of the word at +40h of the scene and the text in the one at +44h, and goes on
//   5  goes on when the text is over, by bit 2 of the word at +3ch, or without a text when action 16 is pressed, in the halfword at 801ac8dch (isPressed, 80165cech)
//   6  when the file is there: a fade to 0 with -1, and goes on
//   7  goes on when it is dark
//   8  clears bit 11 again, calls leavePicture (8011f74ch) with the last argument, and returns 1
// From step 3 on, the one it has gone on to, the picture is drawn at the end of each frame (drawPicture, 8011f23ch).
//
// Side effects: those.

using namespace game;

namespace {

template <s32 first>
s32 look(u32 scene, u32 number, s32 text, s16 comesBack) {
    const Ref<u32> flags{scene + 0xae8};
    for (s16 step = 0;;) {
        bool goesOn = false;
        switch (step) {
            case 0: goesOn = true; break;
            case 1:
                startLoading(0x801acea8, number, read<u32>(0x80191318));
                goesOn = true;
                break;
            case 2:
                if (sceneState()) break;
                startFade(0, 0, 1);
                library::nextFrame();
                write<u32>(flags.address(), flags | 0x880);
                setUpPicture();
                goesOn = true;
                break;
            case 3:
                startFade(255, -1, 1);
                loadZone(scene, read<u8>(scene + 0x11));
                goesOn = true;
                break;
            case 4:
                if (inputMode() != 255) break;
                if (text != -1) {
                    write<u32>(scene + 0x40, read<u32>(scene + 0x40) | 4);
                    write<s32>(scene + 0x44, text);
                }
                goesOn = true;
                break;
            case 5: goesOn = text != -1 ? !(read<u32>(scene + 0x3c) & 4) : u16(isPressed(16, read<u16>(0x801ac8dc))) != 0; break;
            case 6:
                if (sceneState()) break;
                startFade(0, -1, 1);
                goesOn = true;
                break;
            case 7: goesOn = inputMode() == 0; break;
            default:
                write<u32>(flags.address(), flags & ~0x800u);
                leavePicture(scene, comesBack);
                return 1;
        }
        step += goesOn;
        if (step >= first) drawPicture();
        library::nextFrame();
    }
}

s32 lookAtPicture(u32 scene, u32 number, s32 text, s16 comesBack) { return look<3>(scene, number, text, comesBack); }

// Draws it a step late.
s32 lookAtPictureBroken(u32 scene, u32 number, s32 text, s16 comesBack) { return look<4>(scene, number, text, comesBack); }

}  // namespace

PORT(0x8011f9a8, lookAtPicture, lookAtPictureBroken)
