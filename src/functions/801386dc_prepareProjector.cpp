#include "projector.h"
#include "registry.h"

// 801386dc  void prepareProjector(void* memory)
//
// Makes the primitives of the projector (see projector.h), two of each, for the two frame buffers. Most are in the memory given, whose parts' addresses go to the words from 801c15d0h on and to the one at 801c1574h; the rest have their own places. None is blended, and all colours but those of the pictures are black.
//   +140h  12 bytes each, SetDrawMode with page GetTPage(0, 0, 512, 0), which isn't for anything here but how it draws
//   +158h  24, a black rectangle, SetPolyF4, 320 by 240 from (0, 0): the paper
//   +188h  only its address is kept, in the word at 801c15dch
//   +1d8h  52, SetPolyGT4, with its colour, which is 128 everywhere: the upper arrow, 32 by 16 from (144, 16), from (0, 200) of page GetTPage(0, 0, 512, 0), palette GetClut(0, 484)
//   +240h  the same for the lower one, from (144, 208), from (0, 216)
//   +2a8h  24, as the paper; its address goes to 801c1574h. It is made 32 high first, and then 240 like the others
//   +2d8h  24, as the paper, but from y = 208 to 240
//   801c1580h  24, the black screen, as the paper
//   801c14d0h  40, SetPolyFT4, with its colour, also 128: the left half of a page, 160 by 240 from (0, 0), from (0, 0) of page GetTPage(1, 0, 320, 256), palette GetClut(0, 485)
//   801c1520h  40, the right half, from (160, 0), from (32, 0) of page GetTPage(1, 0, 384, 256)
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void setBlack(u32 quad, u16 top, u16 bottom) {
    library::setQuad(quad);
    library::setSemiTrans(quad, 0);
    setCorners(quad, 4, 0, top, 320, bottom);
    for (u32 k = 4; k < 7; k++) write<u8>(quad + k, 0);
}

template <u16 place>
void setArrow(u32 arrow, u16 y, u8 row) {
    library::setShadedTexturedQuad(arrow);
    library::setSemiTrans(arrow, 0);
    library::setShadeTexture(arrow, 0);
    setCorners(arrow, 12, place, y, place + 32, y + 16);
    setTexels(arrow, 12, 0, row, 32, row + 16);
    setGrey(arrow, 128);
    write<u16>(arrow + 26, library::texturePage(0, 0, 512, 0));
    write<u16>(arrow + 14, library::paletteAt(0, 484));
}

void setHalf(u32 half, bool isRight) {
    library::setTexturedQuad(half);
    library::setSemiTrans(half, 0);
    library::setShadeTexture(half, 0);
    for (u32 k = 4; k < 7; k++) write<u8>(half + k, 128);
    const u16 left = isRight ? 160 : 0;
    const u8 column = isRight ? 32 : 0;
    setCorners(half, 8, left, 0, left + 160, 240);
    setTexels(half, 8, column, 0, column + 160, 240);
    write<u16>(half + 22, library::texturePage(1, 0, isRight ? 384 : 320, 256));
    write<u16>(half + 14, library::paletteAt(0, 485));
}

template <u16 place>
void prepare(u32 memory) {
    const Projector projector = c_projector;
    const u32 extra = projector.base + 0xd4;  // 801c1574h
    projector.modes() = memory + 0x140;
    projector.paper() = memory + 0x158;
    write<u32>(projector.base + 0x13c, memory + 0x188);
    projector.up() = memory + 0x1d8;
    projector.down() = memory + 0x240;
    write<u32>(extra, memory + 0x2a8);
    projector.bottom() = memory + 0x2d8;
    for (s32 i = 0; i < 2; i++) {
        library::setDrawMode(projector.modes() + i * 12, 0, 0, library::texturePage(0, 0, 512, 0), 0);
        setBlack(memory + 0x158 + i * 24, 0, 240);
    }
    for (s32 i = 0; i < 2; i++) setBlack(memory + 0x2a8 + i * 24, 0, 240);
    for (s32 i = 0; i < 2; i++) setBlack(memory + 0x2d8 + i * 24, 208, 240);
    for (s32 i = 0; i < 2; i++) setBlack((projector.black() + i * 24).address(), 0, 240);
    for (s32 i = 0; i < 2; i++) setArrow<place>(memory + 0x1d8 + i * 52, 16, 200);
    for (s32 i = 0; i < 2; i++) setArrow<place>(memory + 0x240 + i * 52, 208, 216);
    for (s32 k = 0; k < 2; k++) {
        for (s32 i = 0; i < 2; i++) setHalf((projector.halves() + k * 80 + i * 40).address(), k);
    }
}

}  // namespace

void game::prepareProjector(u32 memory) { prepare<144>(memory); }

namespace {

// Has the arrows one to the right.
void prepareProjectorBroken(u32 memory) { prepare<145>(memory); }

}  // namespace

PORT(0x801386dc, prepareProjector, prepareProjectorBroken)
