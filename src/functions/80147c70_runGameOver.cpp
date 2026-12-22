#include "projector.h"
#include "registry.h"

// 80147c70  void runGameOver()
//
// The task for when the player has died. By steps, a frame each (nextFrame, 8018539ch):
//   0  a countdown of 60; bit 27 of the scene's word at +0ae8h, and clearFlag17 (80144128h) for the player
//   1  goes on when the frame of the player's animation, whose address is at +7ch, is the last, by bit 15 of its halfword at +62h: preparePicture (80163d58h), which is "GAME OVER", I think
//   2  counts down, and at zero setAllStock(2) and a fade to 0 with 90 steps (startFade, 8011cdach)
//   3  goes on when showPicture (80164168h) is over: files 14, 15 and 35 of the archive at 801ace30h, pictures with 16 colours, are read (loadAnyhow, 8011c454h) to the address in the word at 80191318h, each uploaded as it is (uploadPictureAsIs, 80128c0ch), with palettes 31040, 31104 and 31168, and stopAll (80130764h)
//   4  bit 7 of the scene's word, and with 1 in the halfword at 801af300h the player is asked whether to go on, see below. In the end leaveScene (80126c74h) with 0, and that is all
// The question: a fade to 255 with -1, and then every frame, in entry 1 of the ordering table, three textured quadrilaterals on its own stack, 40 bytes each, one set for each frame buffer, which are opaque and take their texture as it is:
//   the first picture   four texels for every unit of its width, with (160, 120) in the middle of its lower edge
//   a digit             20 wide, from (140, 146) on, as high as the second picture, in which it is number 0 to 9 from the left
//   the third picture   its lower right corner at (304, 224)
// Their texels begin at x modulo 64 and y modulo 256 of where the pictures are, and end one before their size. x isn't multiplied by four, as it should be for these.
// The digit begins with 9 and goes down every 30 frames, or at once with action 17, but not below 0 that way (isPressed, 80165cech, with the halfword at 801ac8dch). When it is zero and its 30 frames are over, a fade to 0 with -1, and on when that is done, by inputMode (8011ce38h).
// With action 16 it is the same fade, then 80127554h with the scene, which no session has called and which stays in the guest, bit 2 of the scene's word, leaveScene with 1, two frames more, and the task ends there: the player goes on.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

// Where a picture is and how large, as uploadPictureAsIs tells.
struct Info : View {
    FIELD(u16, page, 0)
    FIELD(s16, x, 2)
    FIELD(s16, y, 4)
    FIELD(s16, width, 6)
    FIELD(u16, height, 8)
};

// A part of a picture, from the column given on, as large as it is on the screen.
void drawPart(u32 entry, u32 quad, Info info, u16 palette, s16 left, s16 top, s16 width, s16 height, s32 column) {
    for (s32 i = 0; i < 4; i++) {
        const u32 corner = quad + i * 8;
        write<u16>(corner + 8, left + (i & 1 ? width : 0));
        write<u16>(corner + 10, top + (i & 2 ? height : 0));
        write<u8>(corner + 12, info.x() % 64 + column + (i & 1 ? width - 1 : 0));
        write<u8>(corner + 13, info.y() % 256 + (i & 2 ? height - 1 : 0));
    }
    write<u16>(quad + 14, palette);
    write<u16>(quad + 22, info.page());
    library::addPrim(entry, quad);
}

void fadeOut() {
    startFade(0, -1, 1);
    do {
        library::nextFrame();
    } while (inputMode());
}

template <s16 frames>
void run() {
    const Scene scene = *c_scene;
    const Actor player = *c_actors;
    const Ref<u32> room{0x80191318};
    const Stack stack(336);
    const u32 quads = stack.address();
    const Info title{{quads + 240}}, digits{{quads + 256}}, help{{quads + 272}};
    for (s32 i = 0; i < 6; i++) {
        const u32 quad = quads + i * 40;
        library::setTexturedQuad(quad);
        library::setSemiTrans(quad, 0);
        library::setShadeTexture(quad, 1);
        for (s32 k = 4; k < 7; k++) write<u8>(quad + k, 128);
    }
    // Returns whether the player goes on.
    const auto ask = [&] {
        startFade(255, -1, 2);
        s16 digit = 9, left = frames;
        do {
            library::nextFrame();
            const u32 entry = drawnBuffer().table() + 4, first = quads + frameBuffer() * 120;
            const s16 titleWidth = title.width() * 4, helpWidth = help.width() * 4;
            drawPart(entry, first, title, 31040, 160 - title.width() * 2, 120 - title.height(), titleWidth, title.height(), 0);
            drawPart(entry, first + 40, digits, 31104, 140, 146, 20, digits.height(), digit * 20);
            drawPart(entry, first + 80, help, 31168, 304 - helpWidth, 224 - help.height(), helpWidth, help.height(), 0);
            if (u16(isPressed(17, read<u16>(0x801ac8dc)))) {
                if (digit) {
                    digit--;
                    left = frames;
                }
            } else if (!--left) {
                if (digit) left = frames;
                digit--;
            }
            if (u16(isPressed(16, read<u16>(0x801ac8dc)))) return true;
        } while (digit > 0 || left > 0);
        return false;
    };
    s16 step = 0, wait = 0;
    do {
        library::nextFrame();
        switch (step) {
            case 0:
                step++;
                wait = 60;
                scene.flags() |= 0x8000000u;
                clearFlag17(c_actors);
                break;
            case 1:
                if (!(read<u16>(read<u32>(player.base + 0x7c) + 98) & 0x8000)) break;
                preparePicture();
                step++;
                break;
            case 2:
                if (wait > 0) {
                    wait--;
                    break;
                }
                setAllStock(2);
                startFade(0, 90, 2);
                step++;
                break;
            case 3: {
                if (!showPicture(0)) break;
                step++;
                const s32 files[] = {14, 15, 35};
                for (s32 i = 0; i < 3; i++) {
                    loadAnyhow(0x801ace30, files[i], room);
                    uploadPictureAsIs(room, 31040 + i * 64, 16, title.base + i * 16);
                }
                stopAll();
                break;
            }
            default:
                scene.flags() |= 0x80u;
                if (read<s16>(0x801af300) == 1) {
                    const bool goesOn = ask();
                    fadeOut();
                    if (goesOn) {
                        call(0x80127554, scene.base);
                        scene.flags() |= 4u;
                        leaveScene(scene.base, 1);
                        library::nextFrame();
                        library::nextFrame();
                        return;
                    }
                }
                leaveScene(scene.base, 0);
                step = -1;
        }
    } while (step >= 0);
}

void runGameOver() { run<30>(); }

// Counts a bit faster.
void runGameOverBroken() { run<29>(); }

}  // namespace

PORT(0x80147c70, runGameOver, runGameOverBroken)
