#include "ported.h"
#include "registry.h"

// 80128df8  s32 uploadColours(u16 palette, s32 offset, const void* colours, s32 count)
//
// Puts colours into video memory, a row of them, with upload (80165eech). The place is that of a palette, as primitives have it: bits 0 to 5 are x in sixteens, the rest is y. The offset is added to x.
// The rectangle is on the stack.
//
// Side effects: that one's. Returns what it returns; the callers don't look.

using namespace game;

namespace {

template <u32 mask>
s32 put(u16 palette, s32 offset, u32 colours, s32 count) {
    const Stack stack(8);
    const Ptr<u16> rectangle{stack.address()};
    rectangle[0] = offset + (palette & mask) * 16;
    rectangle[1] = palette >> 6;
    rectangle[2] = count;
    rectangle[3] = 1;
    return upload(rectangle.address(), colours);
}

}  // namespace

s32 game::uploadColours(u16 palette, s32 offset, u32 colours, s32 count) { return put<0x3f>(palette, offset, colours, count); }

namespace {

// Forgets a bit of x.
s32 uploadColoursBroken(u16 palette, s32 offset, u32 colours, s32 count) { return put<0x1e>(palette, offset, colours, count); }

}  // namespace

PORT(0x80128df8, uploadColours, uploadColoursBroken)
