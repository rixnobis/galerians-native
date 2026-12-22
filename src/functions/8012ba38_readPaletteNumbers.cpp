#include "ported.h"
#include "registry.h"

// 8012ba38  void readPaletteNumbers(Reader* reader)
//
// Reads the part of a sequence that says which palettes its pictures have. The sequence is the one being read in, at the address in the word at 801aff58h, and the stream one next16 (8012b6e4h) reads from. The memory comes from forward1 (8016571ch), whose three further arguments are leftovers the allocation doesn't look at.
// How many there are, 16 bits, isn't kept; the address of the list, a halfword each, goes to +8 of the sequence. For each the stream has four bytes, of which the first isn't used. The second is the number of one of the rectangles readPalettes (8012b90ch) made, and the palette is the one that starts as far from its +4 and +6 as the third and the fourth say, by GetClut;
// or it is 128, and the palette is one of those in the list at +4 of the sequence, by the third.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 fromList>
void readAll(u32 reader) {
    const auto sequence = [](u32 offset) { return read<u32>(read<u32>(0x801aff58) + offset); };
    const s32 count = next16(reader);
    const u32 list = forward1(count * 2, 0, 0, 0);
    write<u32>(read<u32>(0x801aff58) + 8, list);
    for (s32 i = 0; i < count; i++) {
        next8(reader);
        const u32 which = next8(reader), a = next8(reader), b = next8(reader);
        u16 palette;
        if (which == fromList) {
            palette = read<u16>(sequence(4) + a * 2);
        } else {
            const u32 rectangle = sequence(0) + which * 8;
            palette = library::paletteAt(read<s16>(rectangle + 4) + a, read<s16>(rectangle + 6) + b);
        }
        write<u16>(sequence(8) + i * 2, palette);
    }
}

}  // namespace

void game::readPaletteNumbers(u32 reader) { readAll<128>(reader); }

namespace {

// Takes the first rectangle for the list.
void readPaletteNumbersBroken(u32 reader) { readAll<0>(reader); }

}  // namespace

PORT(0x8012ba38, readPaletteNumbers, readPaletteNumbersBroken)
