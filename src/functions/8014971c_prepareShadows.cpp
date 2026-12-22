#include "ported.h"
#include "registry.h"

// 8014971c  void prepareShadows()
//
// Prepares eight textured quadrilaterals, two for each actor, one for each of the two frames in turn, 40 bytes each from 801cb208h on: with SetPolyFT4, blended, with the texture coloured, showing the texels from (32, 224) to (63, 255) of the page at (640, 0), 16 colours, blending mode 2, with the palette at (16, 503). drawShadow (80149824h) draws them.
//
// Side effects: those bytes. Returns nothing.

using namespace game;

namespace {

template <s32 blend>
void prepare() {
    for (u32 quad = 0x801cb208; quad < 0x801cb208 + 8 * 40; quad += 40) {
        library::setTexturedQuad(quad);
        library::setSemiTrans(quad, 1);
        library::setShadeTexture(quad, 0);
        for (u32 i = 0; i < 4; i++) {
            write<u8>(quad + 12 + i * 8, i & 1 ? 63 : 32);
            write<u8>(quad + 13 + i * 8, i & 2 ? 255 : 224);
        }
        write<u16>(quad + 22, library::texturePage(0, blend, 640, 0));
        write<u16>(quad + 14, library::paletteAt(16, 503));
    }
}

}  // namespace

void game::prepareShadows() { prepare<2>(); }

namespace {

void prepareShadowsBroken() { prepare<1>(); }

}  // namespace

PORT(0x8014971c, prepareShadows, prepareShadowsBroken)
