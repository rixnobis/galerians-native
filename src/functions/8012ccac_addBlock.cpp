#include "ported.h"
#include "registry.h"

// 8012ccac  int addBlock(Owner* owner, const Block* block, s16 index, s16 count)
//
// Adds a block of loaded data to the memory that the entries of claimEntry (8012ca08h) and fillEntry (8012c990h) describe. The block is a list of records of two words, count of them, with room for 256;
// at +800h the number of bytes of data and at +804h the data.
//   The records are copied to the end of a table of 200 at 801bc160h, whose length is the halfword at 801bc15ah, and are counted there.
//   The data is copied to where the word at 80191800h points, by halfwords; an odd last byte isn't copied.
//   fillEntry then gets the end of the data, its size, the address of the first record added, the number of them, and index.
// For an index of 5 or more, the halfword at owner+80h is set first to the one at 801bc158h, the entry the owner is going to use: it has to be index.
// Returns the number of the first record added. A negative index returns 1 without doing anything, 200 records or more in all return -1 without doing anything, and an index
// fillEntry refuses returns -1 when everything has been copied.
//
// Side effects: as listed, and what fillEntry changes.

using namespace game;

namespace {

template <s32 limit>
s32 add(u32 owner, u32 block, s16 index, s16 count) {
    if (index < 0) return 1;
    const Ptr<u16> used{0x801bc15a};
    const s16 first = *used;
    if (first + count >= limit) return -1;
    const Ptr<u32> records{0x801bc160 + first * 8u};
    if (index >= 5) write<u16>(owner + 0x80, read<u16>(0x801bc158));
    for (s32 i = 0; i < count; i++) {
        records[i * 2] = read<u32>(block + i * 8);
        records[i * 2 + 1] = read<u32>(block + i * 8 + 4);
        *used += 1;
    }
    const u32 size = read<u32>(block + 0x800), to = read<u32>(0x80191800);
    for (u32 i = 0; i < size / 2; i++) write<u16>(to + i * 2, read<u16>(block + 0x804 + i * 2));
    return fillTableEntry(to + size, size, records.address(), count, index) ? first : -1;
}

}  // namespace

s32 game::addBlock(u32 owner, u32 block, s16 index, s16 count) { return add<200>(owner, block, index, count); }

namespace {

// Lets the table fill up to the last one.
s32 addBlockBroken(u32 owner, u32 block, s16 index, s16 count) { return add<201>(owner, block, index, count); }

}  // namespace

PORT(0x8012ccac, addBlock, addBlockBroken)
