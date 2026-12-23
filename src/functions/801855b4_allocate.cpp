#include "ported.h"
#include "registry.h"

// 801855b4  u32 allocate(u32 size)
//
// Memory from the heap, a multiple of four bytes and at least eight. All of the heap is one row of blocks, each with a header of 8 bytes in front of what is handed out: the address of the block before it, whose top byte says instead whether this one is in use, 0 when it is free, and at +4 that of the one behind it.
// A free one has two more, at +8 and +12: the free ones before and after it in a ring that begins at 801e2260h.
// Goes through the ring from the word at 801e226ch on, and takes the first block that has room for the size and its header. When it has room for 16 more bytes than that, the rest becomes a free block of its own in its place in the ring. Otherwise all of it is taken out of the ring.
// The top byte of the block's first word becomes 255. Returns the address behind the header.
// When there is none, stopWithError (8012b604h) is called with the text at 8011c0c8h, which never comes back; otherwise it would return 0.
//
// Side effects: those.

using namespace game;

namespace {

constexpr u32 c_ring = 0x801e2260;

template <u32 spare>
u32 take(u32 wanted) {
    u32 size = (wanted + 3) & ~3u;
    if (size < 8) size = 8;
    for (u32 block = read<u32>(c_ring + 12); block != c_ring; block = read<u32>(block + 12)) {
        const u32 next = read<u32>(block + 4), room = next - block;
        if (room < size + 8) continue;
        const u32 before = read<u32>(block + 8), after = read<u32>(block + 12);
        if (room < size + spare) {
            write<u32>(before + 12, after);
            write<u32>(after + 8, before);
        } else {
            const u32 rest = block + size + 8;
            write<u32>(rest, block);
            write<u32>(rest + 4, next);
            write<u32>(rest + 8, before);
            write<u32>(rest + 12, after);
            write<u8>(rest + 3, 0);
            write<u32>(next, rest);
            write<u32>(block + 4, rest);
            write<u32>(before + 12, rest);
            write<u32>(after + 8, rest);
        }
        write<u8>(block + 3, 255);
        return block + 8;
    }
    call(0x8012b604, 0x8011c0c8u);
    return 0;
}

u32 allocate(u32 size) { return take<24>(size); }

// Leaves smaller pieces.
u32 allocateBroken(u32 size) { return take<16>(size); }

}  // namespace

PORT(0x801855b4, allocate, allocateBroken)
