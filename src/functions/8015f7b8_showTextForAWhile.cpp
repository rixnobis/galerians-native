#include "stills.h"
#include "registry.h"

// 8015f7b8  void showTextForAWhile(Scene* scene, u32 text)
//
// showWithText (8015eaf8h), but it isn't the end of the text that ends step 2: the picture stays until 91 frames have been counted, and these are counted only from step 2 on. Then takeChoice (80129a30h) with -1, so that an answer that was given to it isn't left for anybody.
//
// Side effects: those, the text among them, which may still be shown. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 frames>
void show(Ptr<Scene> scene, u32 text) {
    const u32 base = scene.address();
    const auto begin = [&] {
        write<u32>(base + 0x44, text);
        write<u32>(base + 0x40, read<u32>(base + 0x40) | 4);
    };
    showForAWhile(scene, read<u32>(0x80191318), 6, 2, begin, [&](u32 count) {
        if (count < frames) return false;
        takeChoice(-1);
        return true;
    });
}

void showTextForAWhile(Ptr<Scene> scene, u32 text) { show<91>(scene, text); }

// Goes on a frame earlier.
void showTextForAWhileBroken(Ptr<Scene> scene, u32 text) { show<90>(scene, text); }

}  // namespace

PORT(0x8015f7b8, showTextForAWhile, showTextForAWhileBroken)
