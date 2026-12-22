#include "ported.h"
#include "registry.h"

// 8011c4b8  void prepareFade()
//
// Makes the two black quadrilaterals over the whole screen a fade is drawn with, 36 bytes each from 801acbd0h on, shaded and blending, black at all corners, and a drawing mode for each, 12 bytes each from 801acc20h on. The size of the screen is in the halfwords at 80193e30h and 80193e34h. The mode has the page GetTPage gives for mode 2, blending 2, at (640, 0), with dithering.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 blending>
void prepare() {
    for (u32 i = 0; i < 2; i++) {
        const u32 quad = 0x801acbd0 + i * 36;
        const u16 width = read<u16>(0x80193e30), height = read<u16>(0x80193e34);
        library::setShadedQuad(quad);
        library::setSemiTrans(quad, 1);
        for (u32 corner = 0; corner < 4; corner++) {
            write<u16>(quad + 8 + corner * 8, corner & 1 ? width : 0);
            write<u16>(quad + 10 + corner * 8, corner & 2 ? height : 0);
            for (u32 k = 4; k < 7; k++) write<u8>(quad + corner * 8 + k, 0);
        }
        const u16 page = library::texturePage(2, blending, 640, 0);
        library::setDrawMode(0x801acc20 + i * 12, 0, 1, page, 0);
    }
}

}  // namespace

void game::prepareFade() { prepare<2>(); }

namespace {

// Blends the other way.
void prepareFadeBroken() { prepare<1>(); }

}  // namespace

PORT(0x8011c4b8, prepareFade, prepareFadeBroken)
