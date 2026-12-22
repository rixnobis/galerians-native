#include "ported.h"
#include "registry.h"

// 8012bca4  void readPieces(Reader* reader)
//
// Reads the pieces of a sequence, the ones drawParts (8012c4f0h) queues, and works out what those need. The sequence is the one being read in, at the address in the word at 801aff58h, and the stream one next16 (8012b6e4h) reads from. The memory comes from forward1 (8016571ch), whose three further arguments are leftovers the allocation doesn't look at.
// How many there are, 16 bits, goes to +1ch of the sequence, and the address of them, 24 bytes each, to +10h. For each the stream has, in this order:
//   16 bits each: width (+8), height (+0ah), and four numbers of places, which are kept times 8, so as offsets, at +0, +2, +4 and +6
//   a byte each: the mode of the texture (+0ch); the number of one of the rectangles readPalettes (8012b90ch) made; what to add to its x and to its y; the number of the palette (+10h, 16 bits); and one that isn't used
//   16 bits, of which the low byte goes to +0dh
// The palette itself, from the list readPaletteNumbers (8012ba38h) made, goes to +0eh. The place in the rectangle, from its +4 and +6 on, gives u, v and the texture page, with textureOf (8012b81ch), which gets it and leaves them on the stack: +14h, +16h and +12h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 placeSize>
void readAll(u32 reader) {
    const auto sequence = [](u32 offset) { return read<u32>(read<u32>(0x801aff58) + offset); };
    const Stack stack(16);
    const Ptr<u16> place{stack.address()}, texture{stack.address() + 8};
    const u16 count = next16(reader);
    write<u16>(read<u32>(0x801aff58) + 0x1c, count);
    const u32 pieces = forward1(s16(count) * 24, 0, 0, 0);
    write<u32>(read<u32>(0x801aff58) + 0x10, pieces);
    for (s32 i = 0; i < read<s16>(read<u32>(0x801aff58) + 0x1c); i++) {
        const u32 piece = pieces + i * 24;
        write<u16>(piece + 8, next16(reader));
        write<u16>(piece + 10, next16(reader));
        for (u32 offset = 0; offset < 8; offset += 2) write<u16>(piece + offset, next16(reader) * placeSize);
        write<u8>(piece + 12, next8(reader));
        const u32 which = next8(reader), x = next8(reader), y = next8(reader);
        write<u16>(piece + 16, next8(reader));
        next8(reader);
        write<u8>(piece + 13, next16(reader));
        write<u16>(piece + 14, read<u16>(sequence(8) + read<u16>(piece + 16) * 2));
        const u32 rectangle = sequence(0) + which * 8;
        place[0] = read<u16>(rectangle + 4) + x;
        place[1] = read<u16>(rectangle + 6) + y;
        textureOf(read<u8>(piece + 12), place.address(), texture.address());
        write<u16>(piece + 18, texture[2]);
        write<u16>(piece + 20, texture[0]);
        write<u16>(piece + 22, texture[1]);
    }
}

}  // namespace

void game::readPieces(u32 reader) { readAll<8>(reader); }

namespace {

// Keeps the numbers as they are.
void readPiecesBroken(u32 reader) { readAll<1>(reader); }

}  // namespace

PORT(0x8012bca4, readPieces, readPiecesBroken)
