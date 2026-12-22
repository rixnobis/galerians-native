#include "ported.h"
#include "registry.h"

// 8015da60  void buildScreens()
//
// Fills in GPU primitives that cover the whole screen of 320 by 240, two copies of each, one per frame buffer:
//   801cb3c8h  four textured and shaded quadrilaterals of 52 bytes: the two copies of the left half, then the two of the right half. Both are opaque and take their texture as it is, colour 128. Eight bits
//              per pixel, palette at 0, 487. The left half shows columns 0 to 160 of the texture page at 320, 256, the right one columns 32 to 192 of the page at 384, 256. So together they are a
//              picture of 320 by 240 that starts at 320, 256
//   801cb378h  two shaded quadrilaterals of 36 bytes, black and semi-transparent, over all of the screen
//   801cb358h  two drawing mode commands of 12 bytes to go with those, for a texture page at 320, 0 with kind 1 of transparency, which adds: so black does nothing, and a brighter shade
//              later on makes the screen fade to white
// The initialising, the page and the palette numbers are done with the library's SetPolyGT4, SetPolyG4, SetSemiTrans, SetShadeTex, GetTPage, GetClut and SetDrawMode. Zeroes the halfword at
// 801cb3c4h too.
//
// Side effects: those 316 bytes, as far as they are written, and the halfword. Returns nothing.

using namespace game;

namespace {

struct Corner {
    u16 x, y;
};

constexpr Corner c_corners[4] = {{0, 0}, {160, 0}, {0, 240}, {160, 240}};

template <s32 rightColumn>
void build() {
    const Ptr<u8> pictures{0x801cb3c8};
    for (s32 half = 0; half < 2; half++) {
        for (s32 copy = 0; copy < 2; copy++) {
            const u32 quad = pictures.address() + (half * 2 + copy) * 52;
            call(0x8017d3c0, quad);
            call(0x8017d2e0, quad, 0);
            call(0x8017d310, quad, 0);
            for (s32 i = 0; i < 4; i++) {
                const u32 corner = quad + i * 12;
                for (s32 channel = 4; channel < 7; channel++) write<u8>(corner + channel, 128);
                write<u16>(corner + 8, c_corners[i].x + half * 160);
                write<u16>(corner + 10, c_corners[i].y);
                write<u8>(corner + 12, c_corners[i].x + half * rightColumn);
                write<u8>(corner + 13, c_corners[i].y);
            }
            write<u16>(quad + 26, call<u16>(0x8017d240, 1, 1, half ? 384 : 320, 256));
            write<u16>(quad + 14, call<u16>(0x8017d280, 0, 487));
        }
    }
    write<u16>(0x801cb3c4, 0);
    for (s32 copy = 0; copy < 2; copy++) {
        const u32 quad = 0x801cb378 + copy * 36;
        call(0x8017d3a0, quad);
        call(0x8017d2e0, quad, 1);
        for (s32 i = 0; i < 4; i++) {
            const u32 corner = quad + i * 8;
            for (s32 channel = 4; channel < 7; channel++) write<u8>(corner + channel, 0);
            write<u16>(corner + 8, c_corners[i].x * 2);
            write<u16>(corner + 10, c_corners[i].y);
        }
        const u32 page = call<u16>(0x8017d240, 0, 1, 320, 0);
        call(0x8017d4b0, 0x801cb358u + copy * 12, 0, 0, page, 0);
    }
}

}  // namespace

void game::buildScreens() { build<32>(); }

namespace {

// Shows the right half from column 0.
void buildScreensBroken() { build<0>(); }

}  // namespace

PORT(0x8015da60, buildScreens, buildScreensBroken)
