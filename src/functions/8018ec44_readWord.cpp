#include "ported.h"
#include "registry.h"

// 8018ec44  u32 readWord(u32 reader)
//
// The next four bytes of what a reader reads, the lowest one first, like readHalf (8018eb98h).
//
// Side effects: the word at +4 of the reader, by four.

using namespace game;

namespace {

template <u32 bytes>
u32 next(u32 reader) {
    const u32 at = read<u32>(reader + 4), data = read<u32>(reader + 32) + at;
    write<u32>(reader + 4, at + bytes);
    u32 value = 0;
    for (u32 i = 0; i < 4; i++) value |= read<u8>(data + i) << i * 8;
    return value;
}

u32 readWord(u32 reader) { return next<4>(reader); }
u32 readWordBroken(u32 reader) { return next<2>(reader); }

}  // namespace

PORT(0x8018ec44, readWord, readWordBroken)
