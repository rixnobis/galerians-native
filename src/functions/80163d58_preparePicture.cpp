#include "ported.h"
#include "registry.h"

// 80163d58  void preparePicture()
//
// Gets the picture ready that showPicture (80164168h) shows: file 16 of the archive at 801ace30h, a picture in the format TIM with 16 colours. First the two halfwords at 801cb49ch and 801cb49eh become zero. The file is read (loadMeanwhile, 8011c2a4h) to the address in the word at 80191318h, the library's OpenTIM and ReadTIM find
// what is in it, into the five words at 801cb4a8h, and the pixels and then the colours are uploaded (80165eech), each with DrawSync(0) after it.
// Then the two quadrilaterals at 801cbf48h, 40 bytes each, one for each frame buffer, are made: textured (8017d380h), half transparent, with their colour used, which is 128 for all three. The picture, four texels for every unit of the width of the rectangle of the pixels, is in the middle of the screen, around (160, 120), the right edge
// one less than that, the lower one not. The texels start at x modulo 64, plus one, and y modulo 256 of the rectangle, both with the sign of the number, and end at x modulo 64 plus the width and y modulo 256 plus the height less one. Page GetTPage(0, 1, x, y), palette GetClut of where the colours are.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 first>
void prepare() {
    write<u16>(0x801cb49c, 0);
    write<u16>(0x801cb49e, 0);
    loadMeanwhile(0x801ace30, 16, read<u32>(0x80191318));
    library::openTim(read<u32>(0x80191318));
    const Tim tim{{0x801cb4a8}};
    library::readTim(tim.base);
    upload(tim.pixelsAt(), tim.pixels());
    library::drawSync(0);
    upload(tim.coloursAt(), tim.colours());
    library::drawSync(0);
    for (u32 quad = 0x801cbf48; quad < 0x801cbf48 + 80; quad += 40) {
        library::setTexturedQuad(quad);
        library::setSemiTrans(quad, 1);
        library::setShadeTexture(quad, 0);
        for (s32 i = 4; i < 7; i++) write<u8>(quad + i, 128);
        const Ptr<s16> at{tim.pixelsAt()};
        const s32 x = at[0], y = at[1], width = at[2] * 4, height = at[3];
        const s32 left = 160 - width / 2, right = left + width - 1, top = 120 - height / 2, bottom = top + height;
        const u8 u = x % 64, v = y % 256;
        write<u16>(quad + 8, left);
        write<u16>(quad + 10, top);
        write<u16>(quad + 16, right);
        write<u16>(quad + 18, top);
        write<u16>(quad + 24, left);
        write<u16>(quad + 26, bottom);
        write<u16>(quad + 32, right);
        write<u16>(quad + 34, bottom);
        write<u8>(quad + 12, u + first);
        write<u8>(quad + 13, v);
        write<u8>(quad + 20, u + width);
        write<u8>(quad + 21, v);
        write<u8>(quad + 28, u + first);
        write<u8>(quad + 29, v + height - 1);
        write<u8>(quad + 36, u + width);
        write<u8>(quad + 37, v + height - 1);
        write<u16>(quad + 22, library::texturePage(0, 1, x, y));
        const Ptr<s16> colours{tim.coloursAt()};
        write<u16>(quad + 14, library::paletteAt(colours[0], colours[1]));
    }
}

}  // namespace

void game::preparePicture() { prepare<1>(); }

namespace {

// Starts at the first texel.
void preparePictureBroken() { prepare<0>(); }

}  // namespace

PORT(0x80163d58, preparePicture, preparePictureBroken)
