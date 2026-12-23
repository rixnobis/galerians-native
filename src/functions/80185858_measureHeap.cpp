#include "ported.h"
#include "registry.h"

// 80185858  u32 measureHeap(u32* total)
//
// How much of the heap is free. Goes through the ring of free blocks from the word at 801e226ch on, see allocate (801855b4h). The sizes of all together, with the 8 bytes of each header, go to the word at the argument. Returns the largest one.
//
// Side effects: that.

using namespace game;

namespace {

template <bool first>
u32 measure(Ptr<u32> total) {
    const u32 ring = 0x801e2260;
    u32 largest = 0;
    total[0] = 0;
    for (u32 block = read<u32>(ring + 12); block != ring; block = read<u32>(block + 12)) {
        const u32 size = read<u32>(block + 4) - block;
        if (first ? !largest : largest < size) largest = size;
        total[0] += size;
    }
    return largest;
}

u32 measureHeap(Ptr<u32> total) { return measure<false>(total); }

// The first for the largest.
u32 measureHeapBroken(Ptr<u32> total) { return measure<true>(total); }

}  // namespace

PORT(0x80185858, measureHeap, measureHeapBroken)
