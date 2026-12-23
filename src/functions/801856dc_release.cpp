#include "ported.h"
#include "registry.h"

// 801856dc  void release(u32 memory)
//
// Gives memory back to the heap, see allocate (801855b4h) for how that looks. Nothing happens when the address isn't in it: below the word at 801e2258h, or more than the word at 801e225ch above that.
// When the block before this one is free, the two become one, which stays where it is in the ring, and when the one behind is free too that is taken out of the ring and becomes part of it as well. When only the one behind is free, this one takes its place in the ring and its room.
// When neither is, it goes to the front of the ring's end, before 801e2260h itself, and is marked as free.
// The header of a block keeps the mark in its top byte whenever the address of the one before it is changed.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

constexpr u32 c_ring = 0x801e2260;

// The block before this one, and the mark stays.
void setBefore(u32 block, u32 before) {
    const u8 mark = read<u8>(block + 3);
    write<u32>(block, before);
    write<u8>(block + 3, mark);
}

template <bool joins>
void giveBack(u32 memory) {
    const u32 start = read<u32>(0x801e2258);
    if (memory < start || start + read<u32>(0x801e225c) < memory) return;
    const u32 block = memory - 8, next = read<u32>(block + 4), before = (read<u32>(block) & 0x00ffffff) | 0x80000000;
    if (!read<u8>(before + 3)) {
        setBefore(next, before);
        write<u32>(before + 4, next);
        if (read<u8>(next + 3) || !joins) return;
        write<u32>(before + 4, read<u32>(next + 4));
        setBefore(read<u32>(next + 4), before);
        write<u32>(read<u32>(next + 8) + 12, read<u32>(next + 12));
        write<u32>(read<u32>(next + 12) + 8, read<u32>(next + 8));
        return;
    }
    if (!read<u8>(next + 3)) {
        write<u32>(block + 4, read<u32>(next + 4));
        setBefore(read<u32>(next + 4), block);
        write<u32>(block + 8, read<u32>(next + 8));
        write<u32>(block + 12, read<u32>(next + 12));
        write<u32>(read<u32>(next + 8) + 12, block);
        write<u32>(read<u32>(next + 12) + 8, block);
    } else {
        write<u32>(block + 8, c_ring);
        write<u32>(block + 12, read<u32>(c_ring + 12));
        write<u32>(read<u32>(c_ring + 12) + 8, block);
        write<u32>(c_ring + 12, block);
    }
    write<u8>(block + 3, 0);
}

void release(u32 memory) { giveBack<true>(memory); }

// Leaves a free block behind it alone.
void releaseBroken(u32 memory) { giveBack<false>(memory); }

}  // namespace

PORT(0x801856dc, release, releaseBroken)
