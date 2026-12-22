#include "boot.h"
#include "registry.h"

// 80160584  void prepareStatus()
//
// Makes everything drawStatus (80160dd0h) draws, two of each. File 34 of the archive at 801ace30h is read to the address in the word at 80191318h (loadMeanwhile, 8011c2a4h), and its pictures go to video memory with their palettes in a row from (0, 505) on (uploadPalettes, 8016048ch).
//   801cbf98h, 801cb4c0h, 801cc0d0h, 801cb560h   textured quadrilaterals, 40 bytes for each of the two, in grey 128, which don't blend, with the palette at (0, 505). The first at (230, 35), 80 by 48, with the texture from (128, 0) on; the second at (230, 59), 44 by 12, and the third at (228, 30), 23 by 12, whose place in the texture is up to drawStatus;
//               the fourth at (230, 30), 80 by 48, with the texture from (0, 64) on. The page is the one GetTPage gives for (992, 256), and for the fourth (960, 320)
//   801cb7b0h   a drawing mode, 12 bytes each, with the page for (32, 224)
//   801cbff8h   three bars, 36 bytes each and 72 from one to the next, shaded quadrilaterals that don't blend, from (274, 43) on, 35 by 3, and each 10 further down. All corners of a bar have one colour: (211, 166, 31), (144, 48, 214) and white
//   801cb7c8h   the ring, 40 pieces of 24 bytes and 48 from one to the next, quadrilaterals that blend, in (128, 0, 0). The middle is at (270, 54), and a piece goes from 16 to 22 away from it. The first one starts at an angle of 3072, straight up, and each is 102 wide, but the last one ends where the first starts
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

struct Box {
    u16 x, y, width, height;
};

template <s32 last>
void prepare() {
    const Ref<u32> pack{0x80191318};
    loadMeanwhile(0x801ace30, 34, pack);
    uploadPalettes(pack, 0, 505);
    const auto place = [](u32 quad, Box box) {
        for (u32 corner = 0; corner < 4; corner++) {
            // Corners are 8 bytes apart: a texture or a colour is between them.
            write<u16>(quad + 8 + corner * 8, box.x + (corner & 1 ? box.width : 0));
            write<u16>(quad + 10 + corner * 8, box.y + (corner & 2 ? box.height : 0));
        }
    };
    const auto picture = [&](u32 quad, Box box, s32 pageX, s32 pageY) {
        library::setTexturedQuad(quad);
        library::setSemiTrans(quad, 0);
        library::setShadeTexture(quad, 0);
        for (u32 k = 4; k < 7; k++) write<u8>(quad + k, 128);
        place(quad, box);
        write<u16>(quad + 22, library::texturePage(0, 0, pageX, pageY));
        write<u16>(quad + 14, library::paletteAt(0, 505));
    };
    const auto texture = [](u32 quad, u8 u, u8 v) {
        for (u32 corner = 0; corner < 4; corner++) {
            write<u8>(quad + 12 + corner * 8, u + (corner & 1 ? 80 : 0));
            write<u8>(quad + 13 + corner * 8, v + (corner & 2 ? 48 : 0));
        }
    };
    for (u32 i = 0; i < 2; i++) {
        picture(0x801cbf98 + i * 40, {230, 35, 80, 48}, 992, 256);
        texture(0x801cbf98 + i * 40, 128, 0);
        library::setDrawMode(0x801cb7b0 + i * 12, 0, 0, library::texturePage(0, 0, 32, 224), 0);
        picture(0x801cb4c0 + i * 40, {230, 59, 44, 12}, 992, 256);
        picture(0x801cc0d0 + i * 40, {228, 30, 23, 12}, 992, 256);
    }
    static constexpr u8 c_colours[3][3] = {{211, 166, 31}, {144, 48, 214}, {255, 255, 255}};
    for (u32 bar = 0; bar < 3; bar++) {
        for (u32 i = 0; i < 2; i++) {
            const u32 quad = 0x801cbff8 + bar * 72 + i * 36;
            library::setShadedQuad(quad);
            library::setSemiTrans(quad, 0);
            for (u32 corner = 0; corner < 4; corner++) {
                for (u32 k = 0; k < 3; k++) write<u8>(quad + 4 + corner * 8 + k, c_colours[bar][k]);
            }
            place(quad, {274, u16(43 + bar * 10), 35, 3});
        }
    }
    s32 angle = 3072;
    for (s32 piece = 0; piece < 40; piece++) {
        for (u32 i = 0; i < 2; i++) {
            const u32 quad = 0x801cb7c8 + piece * 48 + i * 24;
            library::setQuad(quad);
            library::setSemiTrans(quad, 1);
            write<u8>(quad + 4, 128);
            write<u8>(quad + 5, 0);
            write<u8>(quad + 6, 0);
            const s32 ends[2] = {angle, piece < last ? angle + 102 : 3072};
            for (u32 corner = 0; corner < 4; corner++) {
                const s32 away = corner & 2 ? 16 : 22, at = ends[corner & 1];
                write<u16>(quad + 8 + corner * 4, library::rcos(at) * away / 4096 + 270);
                write<u16>(quad + 10 + corner * 4, library::rsin(at) * away / 4096 + 54);
            }
        }
        angle = (angle + 102) & 0xfff;
    }
    for (u32 i = 0; i < 2; i++) {
        picture(0x801cb560 + i * 40, {230, 30, 80, 48}, 960, 320);
        texture(0x801cb560 + i * 40, 0, 64);
    }
}

}  // namespace

void game::prepareStatus() { prepare<39>(); }

namespace {

// Leaves the ring open.
void prepareStatusBroken() { prepare<40>(); }

}  // namespace

PORT(0x80160584, prepareStatus, prepareStatusBroken)
