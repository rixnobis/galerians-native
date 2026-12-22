#include "icons.h"
#include "ported.h"
#include "registry.h"

// 801366e0  void drawOthers(unused, u32 icons, const s16* pictures, s16 count, s16 chosen, s16 all)
//
// The same as drawItems (80136328h) for the second window, that of the objects that aren't used up, I think, with these differences:
//   the pictures come from the array, and every place is 32 pixels after the one before, starting at the window's 801c0104h and 801c0106h
//   the signed halfword at 801c00d4h, modulo 256, is added to how far down in the texture they are; palette from 80192a14h
//   with six or more and all being zero, the range is that of the halfwords at 801c1488h and 801c148ah, and the first picture taken is the one of the first drawn
//   an empty place is 96 across in the texture
//   the chosen one is bright when the halfword at 801c0108h is 2
//
// Side effects: the primitives and the table entry. Returns nothing.

using namespace game;

namespace {

template <s32 places>
void draw(u32 icons, Ptr<s16> pictures, s16 count, s16 chosen, s16 all) {
    const u32 table = iconTable(), window = 0x801c0100;
    s32 first = 0;
    if (count >= 6 && all == 0) {
        first = read<s16>(0x801c1488);
        count = read<u16>(0x801c148a) + 1;
    }
    const auto inUse = [] { return read<s16>(0x801c0108) == 2; };
    for (s32 i = first; i < count; i++, icons += 64) {
        const s16 picture = pictures[i];
        const Icon icon{u16(read<u16>(window + 4) + i * 32), read<u16>(window + 6), u8(picture % 8 * 32), u8(read<s16>(0x801c00d4) + picture / 8 * 32), read<u16>(0x80192a14)};
        queueIcon(table, icons, icon, i - chosen, inUse());
    }
    for (s32 i = count; i < places; i++, icons += 64) {
        const Icon icon{u16(read<u16>(window + 4) + i * 32), read<u16>(window + 6), 96, u8(read<s16>(0x801c00e4)), read<u16>(0x80192a18)};
        queueIcon(table, icons, icon, i - chosen, inUse());
    }
}

}  // namespace

void game::drawOthers(u32, u32 icons, Ptr<s16> pictures, s16 count, s16 chosen, s16 all) { draw<5>(icons, pictures, count, chosen, all); }

namespace {

// Leaves the last empty place out.
void drawOthersBroken(u32, u32 icons, Ptr<s16> pictures, s16 count, s16 chosen, s16 all) { draw<4>(icons, pictures, count, chosen, all); }

}  // namespace

PORT(0x801366e0, drawOthers, drawOthersBroken)
