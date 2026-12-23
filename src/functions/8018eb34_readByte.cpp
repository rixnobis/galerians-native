#include "ported.h"
#include "registry.h"

// 8018eb34  u8 readByte(u32 reader)
//
// The next byte of what a reader reads. The word at +32 is where the data begins, and the one at +4 how far it is, which goes on by 1. See readHalf (8018eb98h).
//
// Side effects: that.

using namespace game;

namespace {

template <u32 bytes>
u32 next(u32 reader) {
    Ref<u32> at(reader + 4);
    const u32 data = read<u32>(reader + 32) + at;
    at += bytes;
    u32 value = 0;
    for (u32 i = 0; i < 1; i++) value |= read<u8>(data + i) << i * 8;
    return u8(value);
}

u32 readByte(u32 reader) { return next<1>(reader); }
u32 readByteBroken(u32 reader) { return next<2>(reader); }

}  // namespace

PORT(0x8018eb34, readByte, readByteBroken)
