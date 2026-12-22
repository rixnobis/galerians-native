#include "ported.h"
#include "registry.h"

// 8012c1c4  Sequence* createSequence(const void* data, u32 places)
//
// Makes a sequence out of the data for it: 36 bytes from forward1 (8016571ch), of which the six words from +0 on and the four halfwords from +18h on become zero and the word at +20h the second argument, which rectangleOf (8012b8a8h) looks the places of palettes up in. Another 16 bytes at +4 are for the list of palettes read one by one.
// Then openReader starts a stream at the data, the first 32 bits of it are passed over (next32, 8012b674h), and readSequence (8012c02ch) does the rest. Returns the sequence. An allocation that fails isn't looked at.
//
// 8012b638  Reader* openReader(const void* data)
//
// Sets up the one reader there is, at 801b24e8h: where the data starts, and two words of 0, the first of which is how far it has been read. Returns its address.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 secondWord>
u32 open(u32 data) {
    write<u32>(0x801b24e8, data);
    write<u32>(0x801b24ec, 0);
    write<u32>(0x801b24f0, secondWord);
    return 0x801b24e8;
}

u32 openReader(u32 data) { return open<0>(data); }

u32 openReaderBroken(u32 data) { return open<1>(data); }

template <u32 size>
u32 create(u32 data, u32 places) {
    const u32 sequence = forward1(size, 0, 0, 0);
    write<u16>(sequence + 0x18, 0);
    for (u32 i = 0; i < 24; i += 4) write<u32>(sequence + i, 0);
    for (u32 i = 0x1a; i < 0x20; i += 2) write<u16>(sequence + i, 0);
    write<u32>(sequence + 0x20, places);
    write<u32>(sequence + 4, forward1(16, 0, 0, 0));
    const u32 reader = openReader(data);
    next32(reader);
    readSequence(reader, sequence);
    return sequence;
}

}  // namespace

u32 game::createSequence(u32 data, u32 places) { return create<36>(data, places); }

namespace {

// Takes more than it needs.
u32 createSequenceBroken(u32 data, u32 places) { return create<40>(data, places); }

}  // namespace

PORT(0x8012b638, openReader, openReaderBroken)
PORT(0x8012c1c4, createSequence, createSequenceBroken)
