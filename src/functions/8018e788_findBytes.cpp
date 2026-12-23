#include "ported.h"
#include "registry.h"

// 8018e788  u32 findBytes(u32 archive, u32 to)
//
// Looks up the file whose number is in the halfword at +112 of an archive, like findSectors (8018e718h), in the kind of archive that knows sizes to the byte. In the table at the address at +84 each file has 8 bytes from +8 on, three halfwords of which are read: the first sector, for the word at +104 of the archive, the number of sectors, for the one at +108, and how many bytes there are in the last one, for the halfword at +114.
// If that isn't 0 the word at +108 is one less, the number of full sectors.
// Returns the second argument, or, if that is 0, memory from the heap (801855b4h) for the full sectors, 2048 bytes each, and the bytes behind them, or 0 when there is none.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 last>
u32 find(u32 archive, u32 to) {
    const u32 file = read<u32>(archive + 84) + 8 + read<u16>(archive + 112) * 8;
    Ref<u32> count(archive + 108);
    Ref<u16> rest(archive + 114);
    write<u32>(archive + 104, read<u16>(file));
    count = read<u16>(file + 2);
    rest = read<u16>(file + 4);
    if (rest) count -= last;
    return to ? to : library::allocate(count * 2048 + rest);
}

u32 findBytes(u32 archive, u32 to) { return find<1>(archive, to); }

// Counts the last one as a full one.
u32 findBytesBroken(u32 archive, u32 to) { return find<0>(archive, to); }

}  // namespace

PORT(0x8018e788, findBytes, findBytesBroken)
