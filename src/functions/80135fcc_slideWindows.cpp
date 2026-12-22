#include "ported.h"
#include "registry.h"

// 80135fcc  s32 slideWindows()
//
// Moves the three windows of the menu at 801c1468h, 16 bytes each, toward where they should be, and returns 1 while any of them does more than creep. For x and y each, all signed halfwords:
//   +4, +0ah  where it should be      +6, +0ch  where it is      +8, +0eh  the part of the way it goes in a call
// With that part above zero it goes the difference divided by it, rounded toward zero; when that is nothing and the difference isn't, one pixel, which isn't counted for the result. So it slows down as it gets
// there. The part never changes here.
// Then the place of each on the screen, the two halfwords at 801c00f4h + 8 * i, is that plus the place of all of them at 801c00b4h and 801c00b6h.
// When it returns 1 it has called limitDrawing(1), 80136ab4h, first.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 creep>
bool slide(u32 target, u32 place, u32 part) {
    const s16 parts = read<s16>(part);
    const s32 difference = read<s16>(target) - read<s16>(place);
    if (parts <= 0 || !difference) return false;
    const s16 way = divide(difference, parts);
    write<u16>(place, read<u16>(place) + (way ? way : difference > 0 ? creep : -creep));
    return way != 0;
}

template <s32 creep>
s32 slideAll() {
    bool moved = false;
    for (s32 i = 0; i < 3; i++) {
        const u32 window = 0x801c1468 + i * 16, shown = 0x801c00f4 + i * 8;
        moved |= slide<creep>(window + 4, window + 6, window + 8);
        moved |= slide<creep>(window + 0xa, window + 0xc, window + 0xe);
        write<u16>(shown, read<u16>(0x801c00b4) + read<u16>(window + 6));
        write<u16>(shown + 2, read<u16>(0x801c00b6) + read<u16>(window + 0xc));
    }
    if (moved) limitDrawing(1);
    return moved;
}

}  // namespace

s32 game::slideWindows() { return slideAll<1>(); }

namespace {

// Stays where it is instead of creeping.
s32 slideWindowsBroken() { return slideAll<0>(); }

}  // namespace

PORT(0x80135fcc, slideWindows, slideWindowsBroken)
