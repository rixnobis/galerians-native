#include "game.h"
#include "ported.h"
#include "registry.h"

// 80136148  void drawIconStrip(unused, Slot* slots, s16 selected, s16 count)
//
// Builds a row of 32 by 32 sprites and hangs them on entry 8 of the current ordering table. slots has 64 bytes for each: two copies of a 20-byte
// sprite, then at +28h two copies of a 12-byte primitive that is only linked, after the sprite. The word at 801e258ch says which copy.
// Sprite i gets:
//   colour table  the halfword at 80192a18h
//   position      x from the halfword at 801c00f4h plus 32 i, y from the one at 801c00f6h
//   texture       column i % 8 and row i / 8 of a sheet of 32 by 32 pictures, down by the remainder of the signed halfword at 801c00e4h by 256
//   shade         48 less 8 for each step away from the selected one, not under 0; the selected one is 128 when the
//                 halfword at 801c0108h is zero, and 48 otherwise
// Nothing happens for a count of zero or less. The first argument is not looked at.
//
// Side effects: those fields of the sprites, the tags, the ordering table entry. Returns nothing.

using namespace game;

namespace {

struct Sprite : View {
    FIELD_ARRAY(u8, colour, 4)
    FIELD(u16, x, 8)
    FIELD(u16, y, 10)
    FIELD(u8, u, 12)
    FIELD(u8, v, 13)
    FIELD(u16, clut, 14)
    FIELD(u16, width, 16)
    FIELD(u16, height, 18)
};

template <s32 perRow>
void draw(u32 slots, s16 selected, s16 count) {
    const u32 entry = (game::orderingTable() + 8).address();
    for (s32 i = 0; i < count; i++) {
        const u32 slot = slots + i * 64;
        const u32 copy = read<u32>(0x801e258c);
        const Sprite sprite{{slot + copy * 20}};
        sprite.clut() = u16(read<u16>(0x80192a18));
        sprite.x() = read<u16>(0x801c00f4) + i * 32;
        sprite.y() = u16(read<u16>(0x801c00f6));
        sprite.u() = i % perRow * 32;
        sprite.v() = i / perRow * 32 + read<s16>(0x801c00e4) % 256;
        sprite.width() = 32;
        sprite.height() = 32;
        s32 shade = 48 - (i < selected ? selected - i : i - selected) * 8;
        if (shade < 0) shade = 0;
        if (i == selected && read<s16>(0x801c0108) == 0) shade = 128;
        for (u32 channel = 0; channel < 3; channel++) sprite.colour()[channel] = shade;
        game::link(sprite.base, entry);
        game::link(slot + 40 + copy * 12, entry);
    }
}

}  // namespace

void game::drawIconStrip(u32, u32 slots, s16 selected, s16 count) { draw<8>(slots, selected, count); }

namespace {

// Takes the sheet for four pictures wide.
void drawIconStripBroken(u32, u32 slots, s16 selected, s16 count) { draw<4>(slots, selected, count); }

}  // namespace

PORT(0x80136148, drawIconStrip, drawIconStripBroken)
