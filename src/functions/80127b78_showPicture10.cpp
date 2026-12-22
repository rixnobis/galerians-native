#include "ported.h"
#include "registry.h"

// 80127b78  void showPicture10()
//
// A task that shows a picture and never ends. The library's 8018e0d8h gets 1 when the word at 80193e04h is zero, and else 0, and 8018e2c4h opens DISPLAY.CDB, the name at 8011a580h, as the archive at 801ace30h. File 10 of it is read to the address in the word at 80191310h (loadFile, 8011c1a4h), and 8018e3dch lets go of what opening it took. uploadPictureAsIs (80128c0ch) uploads it, with palette 7940h and 256 colours.
// The four sprites of queueFullPicture (801278e8h), 20 bytes each from 801afe20h on, are made ready, in the colours they have and grey 128. From then on that function shows it, by the page that came with it, every frame.
//
// Side effects: those. It doesn't return.
//
// No session has called it.

using namespace game;

namespace {

template <s32 number>
void show() {
    const Stack stack(32);
    const u32 info = stack.address(), archive = 0x801ace30;
    call(0x8018e0d8, u32(read<u32>(0x80193e04) == 0));
    call(0x8018e2c4, archive, 0x8011a580u);
    loadFile(archive, number, read<u32>(0x80191310));
    call(0x8018e3dc, archive);
    uploadPictureAsIs(read<u32>(0x80191310), 0x7940, 256, info);
    library::drawSync(0);
    for (u32 i = 0; i < 4; i++) {
        const u32 sprite = 0x801afe20 + i * 20;
        library::setSprite(sprite);
        library::setShadeTexture(sprite, 1);
        for (u32 k = 4; k < 7; k++) write<u8>(sprite + k, 128);
    }
    for (;;) {
        queueFullPicture(read<s16>(info));
        library::nextFrame();
    }
}

void showPicture10() { show<10>(); }

// Another one.
void showPicture10Broken() { show<9>(); }

}  // namespace

PORT(0x80127b78, showPicture10, showPicture10Broken)
