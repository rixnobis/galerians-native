#include "ported.h"
#include "registry.h"

// 80136e38  void moveWindow(unused, s16* stage)
//
// Animates part of a menu: three points that slide to their places, and a window that things are clipped to.
//   stage 0  starts: 6 steps, a window of 278 by 54; goes on as stage 1
//   stage 1  the points move toward the ones in the table at 801929e0h, 8 bytes each; when there are no steps left it only goes to stage 2
//   stage 2  nothing
//   stage 3  starts again with 6 steps, and goes on as stage 4
//   stage 4, 5  the points move toward the ones in the table at 80192a04h, 4 bytes each; when there are no steps left the stage goes up by one, and the window is still drawn
//   any other  nothing
// The points are pairs of halfwords at 801c00b0h. A step is the difference divided by the steps left, 801c00a8h, rounding toward zero, for each coordinate, so that the last one lands on the target; it also makes the
// window 280 by 56 (801c00a4h and 801c00a6h) and takes one off the steps.
// Drawing the window: it is centred on 160, 189, with its corner kept at 801c00a0h and 801c00a2h. The library's SetDrawArea is used on two primitives of 12 bytes at 801c0070h, two more for the other frame buffer, the word at 801e258ch
// saying which, and buffers 240 lines apart. The first, for the window, is hung on entry 10 of the ordering table, and the second on entry 6: everything from 10 to 7 is
// clipped to the window. The second is for the rectangle at 80192df0h, of which only y is set here; it would be the whole screen. The first rectangle is at 80192de8h.
// The first argument is not looked at.
//
// Side effects: as listed. Returns nothing.

using namespace game;

namespace {

const Ptr<s16> c_width{0x801c00a4}, c_height{0x801c00a6}, c_steps{0x801c00a8}, c_points{0x801c00b0};

void slide(u32 targets, u32 stride) {
    const s32 steps = *c_steps;
    for (u32 i = 0; i < 3; i++) {
        for (u32 axis = 0; axis < 2; axis++) {
            const Ref<s16> point = c_points[i * 2 + axis];
            write<u16>(point.address(), point + divide(read<s16>(targets + i * stride + axis * 2) - point, steps));
        }
    }
    *c_width = 280;
    *c_height = 56;
    *c_steps -= 1;
}

template <s32 middle>
void drawWindow() {
    const Ptr<u32> which{0x801e258c};
    const Ptr<u32> table = orderingTable();
    const s16 width = *c_width, height = *c_height;
    const s16 x = 160 - width / 2, y = middle - height / 2;
    write<u16>(0x801c00a0, x);
    write<u16>(0x801c00a2, y);
    const Ptr<u16> window{0x80192de8}, screen{0x80192df0};
    window[0] = x;
    window[1] = y + *which * 240;
    window[2] = width;
    window[3] = height;
    const u32 clip = 0x801c0070 + *which * 24;
    call(0x80179aa8, clip, window);
    link(clip, (table + 10).address());
    const u32 unclip = 0x801c007c + *which * 24;
    screen[1] = *which * 240;
    call(0x80179aa8, unclip, screen);
    link(unclip, (table + 6).address());
}

template <s32 middle>
void move(Ptr<s16> stage) {
    if (*stage == 0) {
        *c_steps = 6;
        *c_height = 54;
        *c_width = 278;
        *stage += 1;
    }
    if (*stage == 3) {
        *c_steps = 6;
        *stage += 1;
    }
    if (*stage == 1) {
        if (*c_steps == 0) {
            *stage += 1;
            return;
        }
        slide(0x801929e0, 8);
    } else if (*stage == 4 || *stage == 5) {
        if (*c_steps == 0) {
            *stage += 1;
        } else {
            slide(0x80192a04, 4);
        }
    } else {
        return;
    }
    drawWindow<middle>();
}

}  // namespace

void game::moveWindow(u32, Ptr<s16> stage) { move<189>(stage); }

namespace {

// Has it a line lower.
void moveWindowBroken(u32, Ptr<s16> stage) { move<190>(stage); }

}  // namespace

PORT(0x80136e38, moveWindow, moveWindowBroken)
