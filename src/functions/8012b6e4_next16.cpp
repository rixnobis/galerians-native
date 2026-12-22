#include "ported.h"
#include "registry.h"

// 8012b6e4  u16 next16(Reader* reader)
//
// Reads the next 16 bits, low byte first, from a stream: the word at +0 is where it starts and the one at +4 how far it has been read, which goes up by 2. It may be at any address.
//
// Side effects: that word.

using namespace game;

namespace {

template <bool lowFirst>
u32 next(u32 reader) {
    const u32 at = read<u32>(reader) + read<u32>(reader + 4);
    u32 value = 0;
    for (u32 i = 0; i < 2; i++) value |= u32(read<u8>(at + i)) << (lowFirst ? i : 1 - i) * 8;
    write<u32>(reader + 4, read<u32>(reader + 4) + 2);
    return value;
}

}  // namespace

u32 game::next16(u32 reader) { return next<true>(reader); }

namespace {

// Has the bytes the other way round.
u32 next16Broken(u32 reader) { return next<false>(reader); }

}  // namespace

PORT(0x8012b6e4, next16, next16Broken)
