#include "ported.h"
#include "registry.h"

// 8012be88  s32 uploadRow(s32 palette, s16 count, const void* colours)
//
// Puts colours into video memory, a row of them, at the place of a palette, like uploadColours (80128df8h), but with the library's DrawSync(0) before its LoadImage and not after. y has only 9 bits here. Returns what LoadImage does.
//
// Side effects: that. The rectangle is on the stack.

using namespace game;

namespace {

template <u32 mask>
s32 put(s32 palette, u32 count, u32 colours) {
    const Stack stack(8);
    const Ptr<u16> rectangle{stack.address()};
    rectangle[0] = (palette & 0x3f) * 16;
    rectangle[1] = palette >> 6 & mask;
    rectangle[2] = count;
    rectangle[3] = 1;
    library::drawSync(0);
    return library::loadImage(rectangle.address(), colours);
}

}  // namespace

s32 game::uploadRow(s32 palette, u32 count, u32 colours) { return put<0x1ff>(palette, count, colours); }

namespace {

// Only has the upper half of video memory.
s32 uploadRowBroken(s32 palette, u32 count, u32 colours) { return put<0xff>(palette, count, colours); }

}  // namespace

PORT(0x8012be88, uploadRow, uploadRowBroken)
