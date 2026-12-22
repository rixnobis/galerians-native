#include "projector.h"
#include "ported.h"
#include "registry.h"

// 80164538  void prepareDiscScreen(s16 which)
//
// Makes what is drawn while the game asks for another disc, twice for the two frame buffers: textured quadrilaterals, 40 bytes each, that don't blend, in the usual brightness.
// The picture of the disc fills the screen, 320 by 240, in two pieces: the left one, 255 wide, at 801cc130h, and the right one, texels 0 to 64, 80 bytes behind it. Its palette is the halfword at 801939c0h + 4 * which, and its texture pages, with 256 colours, begin at x 320 + 192 * which and 448 + 192 * which in line 0, for 3 at 512 and 640 in line 256.
// Three lines of text, 255 by 16 texels, are all at (33, 112), from the page at (320, 256), with the palette in the halfword at 801939d0h: one by the number, 16 * which down in that page, at 801cc1d0h, and those at 64 and 80 at 801cc220h and 801cc270h, 40 bytes apart for the two buffers.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 between>
void prepare(s16 which) {
    constexpr u32 c_picture = 0x801cc130, c_palettes = 0x801939c0;
    const auto begin = [](u32 quad, u16 page, u16 palette) {
        library::setTexturedQuad(quad);
        library::setSemiTrans(quad, 0);
        for (u32 k = 4; k < 7; k++) write<u8>(quad + k, 128);
        write<u16>(quad + 22, page);
        write<u16>(quad + 14, palette);
    };
    for (s32 piece = 0; piece < 2; piece++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 quad = c_picture + piece * 80 + buffer * 40;
            const u16 page = which == 3 ? library::texturePage(1, 0, piece ? 640 : 512, 256) : library::texturePage(1, 0, which * 192 + (piece ? 448 : 320), 0);
            begin(quad, page, read<u16>(c_palettes + which * 4));
            setCorners(quad, 8, piece ? 255 : 0, 0, piece ? 320 : 255, 240);
            setTexels(quad, 8, 0, 0, piece ? 64 : 255, 240);
        }
    }
    for (s32 buffer = 0; buffer < 2; buffer++) {
        const u8 tops[] = {u8(which * 16), 64, u8(64 + between)};
        for (s32 line = 0; line < 3; line++) {
            const u32 quad = 0x801cc1d0 + line * 80 + buffer * 40;
            begin(quad, library::texturePage(1, 0, 320, 256), read<u16>(c_palettes + 16));
            setCorners(quad, 8, 33, 112, 288, 128);
            setTexels(quad, 8, 0, tops[line], 255, tops[line] + 16);
        }
    }
}

}  // namespace

void game::prepareDiscScreen(s16 which) { prepare<16>(which); }

namespace {

// The last line from further down.
void prepareDiscScreenBroken(s16 which) { prepare<17>(which); }

}  // namespace

PORT(0x80164538, prepareDiscScreen, prepareDiscScreenBroken)
