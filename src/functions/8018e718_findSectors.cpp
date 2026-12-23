#include "ported.h"
#include "registry.h"

// 8018e718  u32 findSectors(u32 archive, u32 to)
//
// Looks up the file whose number is in the halfword at +112 of an archive, in the kind of archive that knows sizes only in sectors. In the table at the address at +84 each file has two halfwords from +4 on: the sector it begins at, which goes to the word at +104 of the archive, and the number of its sectors, which goes to the one at +108. The halfword at +114, how much there is in the last sector, becomes 0.
// Returns the second argument, where to read it to. If that is 0 it is memory from the heap (801855b4h) for all sectors, 2048 bytes each, or 0 when there is none.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 bytes>
u32 find(u32 archive, u32 to) {
    const u32 file = read<u32>(archive + 84) + 4 + read<u16>(archive + 112) * 4;
    write<u32>(archive + 104, read<u16>(file));
    const u32 count = read<u16>(file + 2);
    write<u16>(archive + 114, 0);
    write<u32>(archive + 108, count);
    return to ? to : library::allocate(count * bytes);
}

u32 findSectors(u32 archive, u32 to) { return find<2048>(archive, to); }
u32 findSectorsBroken(u32 archive, u32 to) { return find<2336>(archive, to); }

}  // namespace

PORT(0x8018e718, findSectors, findSectorsBroken)
