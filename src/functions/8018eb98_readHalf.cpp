#include "ported.h"
#include "registry.h"

// 8018eb98  u32 readHalf(u32 reader)
//
// The next two bytes of what a reader reads, the low one first. The word at +32 is where that begins, and the one at +4 how far it is, which goes on by two.
//
// Side effects: that.

using namespace game;

namespace {

template <u32 bytes>
u32 next(u32 reader) {
    const u32 at = read<u32>(reader + 4), data = read<u32>(reader + 32) + at;
    write<u32>(reader + 4, at + bytes);
    return read<u8>(data) | read<u8>(data + 1) << 8;
}

u32 readHalf(u32 reader) { return next<2>(reader); }
u32 readHalfBroken(u32 reader) { return next<1>(reader); }

}  // namespace

PORT(0x8018eb98, readHalf, readHalfBroken)
