#include "ported.h"
#include "registry.h"

// 8012b90c  void readPalettes(Reader* reader)
//
// Reads the part of a sequence that has its colours. The sequence is the one being read in, at the address in the word at 801aff58h, and the stream one next16 (8012b6e4h) reads from. The memory comes from forward1 (8016571ch), whose three further arguments are leftovers the allocation doesn't look at.
// How many there are, 16 bits, goes to +18h of the sequence, and the address of a list of rectangles, 8 bytes each, to +0. For each the stream has two numbers of 16 bits, width and height, and then the pixels. rectangleOf (8012b8a8h) fills in the rectangle from the sequence's own list, at +20h; and the pixels go to video memory, with DrawSync(0) and LoadImage, to the
// place in the rectangle's second half, +4 and +6, with the size from the stream.
//
// 8012b650  u8* addressOf(const Reader* reader)
//
// Returns where the next byte of the stream is.
//
// 8012b660  void moveOn(Reader* reader, s32 bytes)
//
// Moves the stream on.
//
// Side effects: those. The rectangle for LoadImage is on the stack.

using namespace game;

namespace {

}  // namespace

u32 game::addressOf(u32 reader) { return read<u32>(reader) + read<u32>(reader + 4); }
void game::moveOn(u32 reader, s32 bytes) { write<u32>(reader + 4, read<u32>(reader + 4) + bytes); }

namespace {

u32 addressOfBroken(u32 reader) { return read<u32>(reader); }
void moveOnBroken(u32 reader, s32 bytes) { write<u32>(reader + 4, bytes); }

template <s32 pixelSize>
void readAll(u32 reader) {
    const auto sequence = [] { return read<u32>(0x801aff58); };
    const u16 count = next16(reader);
    write<u16>(sequence() + 0x18, count);
    const u32 rectangles = forward1(s16(count) * 8, 0, 0, 0);
    write<u32>(sequence(), rectangles);
    for (s32 i = 0; i < read<s16>(sequence() + 0x18); i++) {
        const u32 width = next16(reader), height = next16(reader), rectangle = rectangles + i * 8;
        rectangleOf(sequence(), i, width, height, rectangle);
        const Stack stack(8);
        const Ptr<u16> place{stack.address()};
        place[0] = read<u16>(rectangle + 4);
        place[1] = read<u16>(rectangle + 6);
        place[2] = width;
        place[3] = height;
        library::drawSync(0);
        library::loadImage(place.address(), addressOf(reader));
        moveOn(reader, width * height * pixelSize);
    }
}

}  // namespace

void game::readPalettes(u32 reader) { readAll<2>(reader); }

namespace {

// Takes the pixels for bytes.
void readPalettesBroken(u32 reader) { readAll<1>(reader); }

}  // namespace

PORT(0x8012b650, addressOf, addressOfBroken)
PORT(0x8012b660, moveOn, moveOnBroken)
PORT(0x8012b90c, readPalettes, readPalettesBroken)
