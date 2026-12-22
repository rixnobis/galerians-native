// The tasks that show a picture on the whole screen, with a flash of white before and after it.
#pragma once

#include "projector.h"

namespace game {

// The steps of showStill (8015de90h), where they are described. Three tasks have them. They differ in the entry of the ordering table everything goes into, in what is done at the end of step 1, in when step 2 is over, by the frames counted, and in from which step on frames are counted.
template <typename Shown, typename IsOver>
void showForAWhile(Ptr<Scene> pointer, u32 to, s32 entry, s32 firstCounted, Shown shown, IsOver isOver) {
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
    const auto queue = [&](u32 primitive) { library::addPrim(drawnBuffer().table() + entry * 4, primitive); };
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
                if (level) break;
                step++;
                shown();
                break;
            case 2:
                drawHalves();
                if (isOver(count)) step++;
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
        if (step >= firstCounted) write<u32>(count.address(), count + 1);
        library::nextFrame();
    }
}

}  // namespace game
