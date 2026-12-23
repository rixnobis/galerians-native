#include "ported.h"
#include "registry.h"

// 8018e644  u32 readBySectors(u32 archive, u32 to)
//
// Reads a file and waits for it, in the kind of archive that knows sizes only in sectors. Looks it up as findSectors (8018e718h) does: by the halfword at +112 in the table at +84, two halfwords for each from +4 on, for the words at +104 and +108, with 0 in the halfword at +114. Then readFound (8018e564h), whose result it returns.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 first>
u32 readIt(u32 archive, u32 to) {
    const u32 file = read<u32>(archive + 84) + first + read<u16>(archive + 112) * 4;
    write<u32>(archive + 104, read<u16>(file));
    const u32 count = read<u16>(file + 2);
    write<u16>(archive + 114, 0);
    write<u32>(archive + 108, count);
    return call<u32>(0x8018e564, archive, to);
}

u32 readBySectors(u32 archive, u32 to) { return readIt<4>(archive, to); }

// The file behind it.
u32 readBySectorsBroken(u32 archive, u32 to) { return readIt<8>(archive, to); }

}  // namespace

PORT(0x8018e644, readBySectors, readBySectorsBroken)
