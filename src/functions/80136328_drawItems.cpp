#include "icons.h"
#include "ported.h"
#include "registry.h"

// 80136328  void drawItems(const u8* menu, u32 icons, s16 count, s16 chosen, s16 all)
//
// Draws the icons of the first of the two item windows, five places of 32 by 32 pixels. icons is where the primitives are, 64 bytes an icon (see icons.h), used from the first one on.
//   the items     from menu: number i has its place at +700h + 4 * i, x and y, on top of the window's own at 801c00fch and 801c00feh, and its picture, a signed halfword n, at +7a4h + 2 * i: that is column n % 8
//                 and row n / 8 of the texture, 32 pixels each. Palette from 80192a10h
//   the empties   for the places from count up to five: x from the window plus 32 a place, texture 128 across and down by the signed halfword at 801c00e4h, modulo 256, palette from 80192a18h
// With six items or more, and all being zero, only some are drawn: from the signed halfword at 801c1478h to the one at 801c147ah, that one included, and that then counts as the count.
// The chosen icon is bright when the halfword at 801c0108h is 1, the others get darker away from it.
//
// Side effects: the primitives and the table entry. Returns nothing.

using namespace game;

namespace {

template <s32 places>
void draw(u32 menu, u32 icons, s16 count, s16 chosen, s16 all) {
    const u32 table = iconTable(), window = 0x801c00f8;
    s32 first = 0;
    if (count >= 6 && all == 0) {
        first = read<s16>(0x801c1478);
        count = read<u16>(0x801c147a) + 1;
    }
    const auto inUse = [] { return read<s16>(0x801c0108) == 1; };
    for (s32 i = first; i < count; i++, icons += 64) {
        const u32 place = menu + 0x700 + i * 4;
        const s16 picture = read<s16>(menu + 0x7a4 + i * 2);
        const Icon icon{u16(read<u16>(window + 4) + read<u16>(place)), u16(read<u16>(window + 6) + read<u16>(place + 2)), u8(picture % 8 * 32), u8(picture / 8 * 32),
                        read<u16>(0x80192a10)};
        queueIcon(table, icons, icon, i - chosen, inUse());
    }
    for (s32 i = count; i < places; i++, icons += 64) {
        const Icon icon{u16(read<u16>(window + 4) + i * 32), read<u16>(window + 6), 128, u8(read<s16>(0x801c00e4)), read<u16>(0x80192a18)};
        queueIcon(table, icons, icon, i - chosen, inUse());
    }
}

}  // namespace

void game::drawItems(u32 menu, u32 icons, s16 count, s16 chosen, s16 all) { draw<5>(menu, icons, count, chosen, all); }

namespace {

// Leaves the last empty place out.
void drawItemsBroken(u32 menu, u32 icons, s16 count, s16 chosen, s16 all) { draw<4>(menu, icons, count, chosen, all); }

}  // namespace

PORT(0x80136328, drawItems, drawItemsBroken)
