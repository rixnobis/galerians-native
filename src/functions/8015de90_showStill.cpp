#include "projector.h"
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
void show(Ptr<Scene> pointer, u32 to) {
    const Scene scene = *pointer;
    const Ref<u32> count{0x801cb3c0};
    const Ref<s16> level{0x801cb3c4};
    const Ptr<u16> kept{0x801cb350};
    const auto zone = [&] { return read<u8>(scene.base + 17); };
    const auto half = [](s32 i) { return 0x801cb3c8 + frameBuffer() * 52 + i * 104; };
    const auto setPages = [&](s32 mode, s32 y, s32 second) {
        for (s32 i = 0; i < 2; i++) {
            const u8 left = i * 32;
            setTexels(half(i), 12, left, 0, left + 160, 240);
            write<u16>(half(i) + 26, library::texturePage(mode, 1, i ? second : 320, y));
            if (mode == 1) write<u16>(half(i) + 14, library::paletteAt(0, 487));
        }
    };
    const auto queue = [](u32 primitive) { library::addPrim(drawnBuffer().table(), primitive); };
    const auto fade = [&](s16 by) {
        const u32 quad = 0x801cb378 + frameBuffer() * 36;
        fadeQuad(Ptr<u8>(quad), by);
        queue(quad);
        queue(0x801cb358 + frameBuffer() * 12);
    };
    const auto drawHalves = [&] {
        for (s32 i = 0; i < 2; i++) queue(half(i));
    };

    for (s32 i = 0; i < 4; i++) {
        const Ref<u32> flags = c_actors[i].flags();
        kept[i] = flags & 0x20000 ? 1 : 0;
        write<u32>(flags.address(), flags | 0x20000);
    }
    library::nextFrame();
    scene.flags() |= 0x80u;
    keepPicture();
    library::drawSync(0);
    library::nextFrame();
    restorePicture();
    library::drawSync(0);
    startLoading(0x801acea8, read<u32>(0x801cb370), to);
    buildScreens();
    write<u32>(count.address(), 0);
    for (s32 step = 0;;) {
        switch (step) {
            case 0:
                setPages(2, 0, 448);
                fade(16);
                drawHalves();
                if (level != 255 || sceneState()) break;
                uploadPicture(to, 320, 256, 31168, 256);
                step++;
                break;
            case 1:
                setPages(1, 256, 384);
                fade(-16);
                drawHalves();
                if (!level) step++;
                break;
            case 2:
                drawHalves();
                if (count >= frames) step++;
                break;
            case 3:
                fade(16);
                drawHalves();
                if (level != 255) break;
                loadZone(scene.base, zone());
                step++;
                break;
            case 4:
                fade(16);
                if (sceneState()) break;
                step++;
                scene.flags() &= ~0x80u;
                showZone(scene.base, zone(), 1);
                break;
            case 5:
                fade(-16);
                if (level) break;
                for (s32 i = 0; i < 4; i++) {
                    const Ref<u32> flags = c_actors[i].flags();
                    write<u32>(flags.address(), kept[i] == 1 ? flags | 0x20000 : flags & ~0x20000u);
                }
                return;
        }
        write<u32>(count.address(), count + 1);
        library::nextFrame();
    }
}

void showStill(Ptr<Scene> scene, u32 to) { show<91>(scene, to); }

// Goes on a frame earlier.
void showStillBroken(Ptr<Scene> scene, u32 to) { show<90>(scene, to); }

}  // namespace

PORT(0x8015de90, showStill, showStillBroken)
