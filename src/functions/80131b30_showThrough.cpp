#include "ported.h"
#include "registry.h"

// 80131b30  void showThrough(void* shapes, const Matrix* matrix)
//
// Makes a part look like glass: gives all its primitives texture coordinates that are where they are on the screen, and for a texture the frame buffer itself, 16-bit pages at (0, 0) for the first set of primitives and (0, 256) for the second. That is what I read into it; nothing calls it, and whoever did would have to have textured primitives there.
// The matrix goes into the GTE. The shapes are the words from +4 of a part on: at +0, +4, +8 and +0ch the addresses of its four lots of primitives, each with its number in the first halfword, and at +10h to +1ch four lists of records of 16 bytes behind a word: a point of three halfwords, and at +8 and +0ch where the corner is in the two sets. Which set it is
// is in the word at 801e258ch.
//   lots 0 and 1   One record for each primitive. Its point goes through RotTransPers. From 256 on x is divided by 256, and is at least 0. From 201 on y is, and is at least 32. For the first set 16 is added to y. The two go to the bytes at +8 and +9 of the corner, and the page to the halfword at +12h.
//   lot 2          136 bytes and four records each. The points at +68h, +70h, +78h and +80h of it go through RotTransPers4. The page, at +1ah of the primitive, 52 bytes for each set, is made here, and has the high four bits of the first x in it. Of each x the low byte counts, and y is what is left when it is divided by 224, with 16 more for the first set.
//   lot 3          The same with 104 bytes, 40 for a set, three records, the points at +50h, +58h and +60h, and RotTransPers3.
// So the coordinates of the first two only fit as long as the place is on the screen, and all of them jump at its edges.
// The library leaves p and the flags at the addresses in the words at 801e2594h and 801e2598h, and what it returns, a quarter of the depth, goes to the one in 801e259ch, but not for lot 2.
//
// Side effects: those, in the GTE as well. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 least>
void show(u32 shapes, u32 matrix) {
    const u16 pages[2] = {library::texturePage(2, 0, 0, 0), library::texturePage(2, 0, 0, 256)};
    library::setTranslation(matrix);
    library::setRotation(matrix);
    const Stack stack(40);
    const u32 place = stack.address();
    const u32 set = read<u32>(0x801e258c), p = read<u32>(0x801e2594), flags = read<u32>(0x801e2598), depth = read<u32>(0x801e259c);

    for (u32 lot = 0; lot < 2; lot++) {
        u32 record = read<u32>(shapes + 16 + lot * 4) + 4;
        for (u32 left = read<u16>(read<u32>(shapes + lot * 4)); left; left--, record += 16) {
            write<u32>(depth, library::projectPoint(record, place, p, flags));
            s32 x = read<s16>(place), y = read<s16>(place + 2);
            if (x >= 256) x >>= 8;
            if (x < 0) x = 0;
            if (y >= 201) y >>= 8;
            if (y < least) y = least;
            if (!set) y += 16;
            const u32 corner = read<u32>(record + 8 + set * 4);
            write<u16>(corner + 8, x | y << 8);
            write<u16>(corner + 18, pages[set]);
        }
    }

    const auto finish = [&](u32 primitive, u32 record, u32 corners) {
        write<u16>(primitive + 26, read<u16>(place) >> 12 | 0x100 | (set << 4 & 0x10) | (set << 10 & 0x800));
        for (u32 k = 0; k < corners; k++) {
            const s32 x = read<u8>(place + k * 8);
            s32 y = read<s16>(place + k * 8 + 2) % 224;
            if (!set) y += 16;
            write<u16>(read<u32>(record + k * 16 + 8 + set * 4) + 8, x | y << 8);
        }
    };
    u32 shape = read<u32>(shapes + 8), record = read<u32>(shapes + 24) + 4;
    u32 left = read<u16>(shape);
    for (shape += 4; left; left--, shape += 136, record += 64) {
        library::projectSquare(shape + 104, shape + 112, shape + 120, shape + 128, place, place + 8, place + 16, place + 24, p, flags);
        finish(shape + set * 52, record, 4);
    }
    shape = read<u32>(shapes + 12);
    record = read<u32>(shapes + 28) + 4;
    left = read<u16>(shape);
    for (shape += 4; left; left--, shape += 104, record += 48) {
        write<u32>(depth, library::projectTriangle(shape + 80, shape + 88, shape + 96, place, place + 8, place + 16, p, flags));
        finish(shape + set * 40, record, 3);
    }
}

void showThrough(u32 shapes, u32 matrix) { show<32>(shapes, matrix); }

// Lets the first two lots go up to the edge.
void showThroughBroken(u32 shapes, u32 matrix) { show<0>(shapes, matrix); }

}  // namespace

PORT(0x80131b30, showThrough, showThroughBroken)
