#include "ported.h"
#include "registry.h"

// 8011f23c  void drawPicture()
//
// Draws a picture of 320 by 240 over the whole screen, as two sprites, because one can't show more than 256 texels across: the first at (0, 0), 256 wide, the second at (256, 0), 64 wide, both from the corner of their texture page, 128 of each colour, not blended.
// There are two sets, taken in turn by the word at 80190ed0h, which this one changes to the other at the end (to 0 if it is neither 0 nor 1). The sprites are 20 bytes each, 40 a set, from 801ad710h on, and their palette is the halfword at 801ad700h. In front of each sprite goes
// a packet of 12 bytes, two a set from 801ad760h on, which are made elsewhere; they should be what sets the texture page.
// All four go into entry 507 of the frame's ordering table, so that they are drawn in the order second packet, second sprite, first packet, first sprite.
//
// Side effects: the sprites, the table, the tags and that word. Returns nothing.

using namespace game;

namespace {

template <u32 grey>
void draw() {
    const u32 set = read<u32>(0x80190ed0);
    const u32 sprites = 0x801ad710 + set * 40, packets = 0x801ad760 + set * 24;
    for (u32 i = 0; i < 2; i++) {
        const u32 sprite = sprites + i * 20;
        write<u8>(sprite + 3, 4);
        write<u8>(sprite + 7, 0x64);
        library::setShadeTexture(sprite, 0);
        for (u32 k = 4; k < 7; k++) write<u8>(sprite + k, grey);
        write<u16>(sprite + 8, i * 256);
        write<u16>(sprite + 10, 0);
        write<u16>(sprite + 12, 0);
        write<u16>(sprite + 14, read<u16>(0x801ad700));
        write<u16>(sprite + 16, i ? 64 : 256);
        write<u16>(sprite + 18, 240);
    }
    const u32 entry = drawnBuffer().table() + 507 * 4;
    for (u32 i = 0; i < 2; i++) {
        link(sprites + i * 20, entry);
        link(packets + i * 12, entry);
    }
    write<u32>(0x80190ed0, set == 0);
}

}  // namespace

void game::drawPicture() { draw<128>(); }

namespace {

// One less of each colour.
void drawPictureBroken() { draw<127>(); }

}  // namespace

PORT(0x8011f23c, drawPicture, drawPictureBroken)
