#include "keypad.h"
#include "registry.h"

// 8011e714  void uploadKeypad()
//
// Uploads the four pictures of the keypad: files 0 to 3 of the pack at the address in the word at 80191318h (fileIn, 80165bcch) with uploadPictureAsIs (80128c0ch), 256 colours each, at the palettes in the first halfwords of the four words at 80190ec0h. What that tells about them goes to 801ad670h, 16 bytes each.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 pictures>
void uploadAll() {
    for (s32 i = 0; i < pictures; i++) {
        uploadPictureAsIs(fileIn(read<u32>(0x80191318), i), read<u16>(0x80190ec0 + i * 4), 256, c_keypad.picture(i).address());
    }
}

}  // namespace

void game::uploadKeypad() { uploadAll<4>(); }

namespace {

// Forgets the small one.
void uploadKeypadBroken() { uploadAll<3>(); }

}  // namespace

PORT(0x8011e714, uploadKeypad, uploadKeypadBroken)
