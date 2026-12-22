#include "ported.h"
#include "registry.h"

// 8012bee4  void readColours(Reader* reader)
//
// Reads one more palette of a sequence. The sequence is the one being read in, at the address in the word at 801aff58h, and the stream one next16 (8012b6e4h) reads from.
// The stream has the number of colours, 16 bits, and then the colours. They go to video memory with uploadRow (8012be88h), to palette 7f40h, always the same, which is also written down in the list at +4 of the sequence, behind those there are by the count at +1eh, which goes up.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u16 palette>
void readOne(u32 reader) {
    const u32 count = next16(reader), sequence = read<u32>(0x801aff58);
    Ref<s16> known{sequence + 0x1e};
    const u32 entry = read<u32>(sequence + 4) + known * 2;
    write<u16>(entry, palette);
    uploadRow(read<u16>(entry), count, addressOf(reader));
    moveOn(reader, count * 2);
    known = known + 1;
}

}  // namespace

void game::readColours(u32 reader) { readOne<0x7f40>(reader); }

namespace {

void readColoursBroken(u32 reader) { readOne<0x7f80>(reader); }

}  // namespace

PORT(0x8012bee4, readColours, readColoursBroken)
