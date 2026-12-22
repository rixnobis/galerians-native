#include "ported.h"
#include "registry.h"

// 801211a8  s32 keepOut(int fromX, int fromY, int* x, int* y)
//
// Moves something from one place to another as far as the room allows. Goes through the shapes of the room, 12 bytes each from the address in the word at 801adb60h on, as many as the word at 801adb64h says, and has each correct the place: slideOffBox (80120d88h) for kinds 0 and 1, slideOffTriangle
// (80120fd0h) for 2 and slideOffCircle (801209c8h) for 3. When one of them says 1 it was in the way, and the place it leaves is tried against all of them (touchesShape, 80121344h). If that is free it is the one, and the result is 1. If not the place to go to is back to what it was, and the next shape
// gets its turn.
// At the end, when any was in the way, the place becomes the one it came from, and the result is 2. When none was, nothing is changed and it is 0.
// A shape of any other kind does nothing itself, but if the one before it was in the way it counts as if it were too: the place, which is back to what it was, is tried again.
//
// Side effects: *x and *y.

using namespace game;

namespace {

template <bool restores>
s32 keep(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y) {
    const auto count = [] { return read<s32>(0x801adb64); };
    const s32 toX = *x, toY = *y;
    Ptr<Shape> shape{read<u32>(0x801adb60)};
    s32 inTheWay = 0, result = 0;
    for (s32 i = 0; i < count(); i++, ++shape) {
        const s32 kind = (*shape).kind();
        if (kind == BOX || kind == BOX_INSIDE_OUT) {
            inTheWay = slideOffBox(fromX, fromY, x, y, shape);
        } else if (kind == TRIANGLE) {
            inTheWay = slideOffTriangle(fromX, fromY, x, y, shape);
        } else if (kind == CIRCLE) {
            inTheWay = slideOffCircle(fromX, fromY, x, y, shape);
        }
        if (inTheWay != 1) continue;
        if (!touchesShape(*x, *y, count(), Ptr<Shape>(read<u32>(0x801adb60)))) return 1;
        result = 2;
        if (restores) {
            *x = toX;
            *y = toY;
        }
    }
    if (result) {
        *x = fromX;
        *y = fromY;
    }
    return result;
}

}  // namespace

s32 game::keepOut(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y) { return keep<true>(fromX, fromY, x, y); }

namespace {

// Goes on from where the shape before left it.
s32 keepOutBroken(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y) { return keep<false>(fromX, fromY, x, y); }

}  // namespace

PORT(0x801211a8, keepOut, keepOutBroken)
