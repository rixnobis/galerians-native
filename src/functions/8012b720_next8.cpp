#include "ported.h"
#include "registry.h"

// 8012b720  u8 next8(Reader* reader)
//
// Reads the next 8 bits from a stream: the word at +0 is where it starts and the one at +4 how far it has been read, which goes up by 1.
//
// Side effects: that word.

using namespace game;

namespace {

template <s32 step>
u32 next(u32 reader) {
    const u32 at = read<u32>(reader) + read<u32>(reader + 4);
    const u8 value = read<u8>(at);
    write<u32>(reader + 4, read<u32>(reader + 4) + step);
    return value;
}

}  // namespace

u32 game::next8(u32 reader) { return next<1>(reader); }

namespace {

// Stays where it is.
u32 next8Broken(u32 reader) { return next<0>(reader); }

}  // namespace

PORT(0x8012b720, next8, next8Broken)
