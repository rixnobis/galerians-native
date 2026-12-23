#include "ported.h"
#include "registry.h"

// 8018554c  void setUpHeap(u32 start, u32 size)
//
// Makes a heap, for allocate (801855b4h), where the blocks are described. Where it is and how large goes to the words at 801e2258h and 801e225ch, and to those at 801e2270h and 801e2274h. The top byte of its first word becomes 255, which stands for a block in use; the rest of that stays as it is. Behind it is the one free block there is, whose words are the start, the address of the last word of the heap, and twice the beginning of the ring at 801e2260h.
// The first two words of that are 0, and the other two the free block. The top byte of the last word is 255; the rest of it stays as it is.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 used>
void setUp(u32 start, u32 size) {
    const u32 ring = 0x801e2260, block = start + 4, last = start + size - 4;
    for (const u32 at : {0x801e2258, 0x801e2270}) {
        write<u32>(at, start);
        write<u32>(at + 4, size);
    }
    write<u32>(ring, 0);
    write<u32>(ring + 4, 0);
    write<u32>(ring + 8, block);
    write<u32>(ring + 12, block);
    write<u32>(block, start & 0x00ffffff);
    write<u32>(block + 4, last);
    write<u32>(block + 8, ring);
    write<u32>(block + 12, ring);
    write<u8>(start + 3, used);
    write<u8>(last + 3, used);
}

void setUpHeap(u32 start, u32 size) { setUp<255>(start, size); }
void setUpHeapBroken(u32 start, u32 size) { setUp<254>(start, size); }

}  // namespace

PORT(0x8018554c, setUpHeap, setUpHeapBroken)
