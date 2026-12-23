#include "ported.h"
#include "registry.h"

// 8018d598  DispEnv* defaultShowing(DispEnv* out, s16 x, s16 y, s16 width, s16 height)
//
// What the library's SetDefDispEnv does: how to show a part of the video memory. The first four halfwords are the numbers, the four behind them, where it is on the screen, 0, and so are the four bytes behind those. Returns the first argument.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 bytes>
u32 setUp(Ptr<u16> out, s16 x, s16 y, s16 width, s16 height) {
    const u16 numbers[] = {u16(x), u16(y), u16(width), u16(height)};
    for (u32 i = 0; i < 8; i++) out[i] = i < 4 ? numbers[i] : 0;
    for (u32 i = 0; i < bytes; i++) write<u8>(out.address() + 16 + i, 0);
    return out.address();
}

u32 defaultShowing(Ptr<u16> out, s16 x, s16 y, s16 width, s16 height) { return setUp<4>(out, x, y, width, height); }
u32 defaultShowingBroken(Ptr<u16> out, s16 x, s16 y, s16 width, s16 height) { return setUp<3>(out, x, y, width, height); }

}  // namespace

PORT(0x8018d598, defaultShowing, defaultShowingBroken)
