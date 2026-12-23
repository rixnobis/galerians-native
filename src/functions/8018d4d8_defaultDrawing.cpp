#include "ported.h"
#include "registry.h"

// 8018d4d8  DrawEnv* defaultDrawing(DrawEnv* out, s16 x, s16 y, s16 width, s32 height)
//
// What the library's SetDefDrawEnv does: how to draw into a part of the video memory. The area is the four numbers, the origin its corner, no part of the texture repeats, the texture page is 10, dithering is on, and the background isn't drawn, with 0 for its colour and for the byte at +24. Whether it may draw while the picture is shown, the byte at +23, is 1 when the height is below 257, or, with 1 or anything but 0 from GetVideoMode (80172ff4h), PAL, below 289. Returns the first argument.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 lines>
u32 setUp(Ptr<u16> out, s16 x, s16 y, s16 width, s32 height) {
    const u32 mode = call<u32>(0x80172ff4);
    const u16 numbers[] = {u16(x), u16(y), u16(width), u16(height), u16(x), u16(y), 0, 0, 0, 0, 10};
    for (u32 i = 0; i < 11; i++) out[i] = numbers[i];
    const u8 flags[] = {1, height < (mode ? 289 : lines), 0, 0, 0, 0};
    for (u32 i = 0; i < 6; i++) write<u8>(out.address() + 22 + i, flags[i]);
    return out.address();
}

u32 defaultDrawing(Ptr<u16> out, s16 x, s16 y, s16 width, s32 height) { return setUp<257>(out, x, y, width, height); }
u32 defaultDrawingBroken(Ptr<u16> out, s16 x, s16 y, s16 width, s32 height) { return setUp<256>(out, x, y, width, height); }

}  // namespace

PORT(0x8018d4d8, defaultDrawing, defaultDrawingBroken)
