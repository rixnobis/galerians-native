#include "ported.h"
#include "registry.h"

// 8013a038  void clearBlocks()
//
// Starts the list pushBlock (8013a080h) adds to: zeroes how many there are, the halfword at 801c16e4h, and the nine records of 12 bytes behind it at 801c16e8h, and sets the word at 80192f68h, where the
// last block starts, to the one at 80191310h, the end of the memory for them.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void clear() {
    write<u16>(0x801c16e4, 0);
    write<u32>(0x80192f68, read<u32>(0x80191310));
    for (s32 i = 0; i < count * 3; i++) write<u32>(0x801c16e8 + i * 4, 0);
}

}  // namespace

void game::clearBlocks() { clear<9>(); }

namespace {

// Misses the last one.
void clearBlocksBroken() { clear<8>(); }

}  // namespace

PORT(0x8013a038, clearBlocks, clearBlocksBroken)
