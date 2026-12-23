#include "ported.h"
#include "registry.h"

// 8018eb58  s16 readSignedHalf(u32 reader)
//
// The next two bytes of what a reader reads, the low one first, with their sign. The word at +32 is where the data begins, and the one at +4 how far it is, which goes on by 2. See readHalf (8018eb98h).
//
// Side effects: that.

using namespace game;

namespace {

template <u32 bytes>
s32 next(u32 reader) {
    Ref<u32> at(reader + 4);
    const u32 data = read<u32>(reader + 32) + at;
    at += bytes;
    u32 value = 0;
    for (u32 i = 0; i < 2; i++) value |= read<u8>(data + i) << i * 8;
    return s16(value);
}

s32 readSignedHalf(u32 reader) { return next<2>(reader); }
s32 readSignedHalfBroken(u32 reader) { return next<1>(reader); }

}  // namespace

PORT(0x8018eb58, readSignedHalf, readSignedHalfBroken)
