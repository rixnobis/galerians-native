#include "ported.h"
#include "registry.h"

// 80190b90  u32 firstSector(u32 stream)
//
// Where a stream (openStream, 80190658h) begins on the disc: the second word of the piece of the list with the number in the signed halfword at +38, 12 bytes at the address at +12 of the list. When the list, at +8, doesn't have 1 in the first word it is 0.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 word>
u32 sector(u32 stream) {
    const u32 list = read<u32>(stream + 8);
    if (read<u32>(list) != 1) return 0;
    return read<u32>(read<u32>(list + 12) + read<s16>(stream + 38) * 12 + word * 4);
}

u32 firstSector(u32 stream) { return sector<1>(stream); }

// The last one.
u32 firstSectorBroken(u32 stream) { return sector<2>(stream); }

}  // namespace

PORT(0x80190b90, firstSector, firstSectorBroken)
