#include "ported.h"
#include "registry.h"

// 80120d88  int slideOffBox(int fromX, int fromY, int* x, int* y, const Shape* shape)
//
// For a shape of kind 0 or 1, a box: tells whether (*x, *y) is where the box does not want it, and corrects it if it can. Kind 0 wants it inside,
// anything else outside; edges are inside.
// Returns 0 and changes nothing when the position is fine. Otherwise returns 1, after trying the sides whose bit is set in the word at +10h of
// the box, in the order 0 left, 1 the one at y + height, 2 right, 3 the one at y, with slideAlongEdge (801218b0h) for the move from (fromX, fromY)
// to (*x, *y). The first side that is hit gives the new position and ends the search. With none hit the position stays as it was, and the result
// is 1 all the same.
// The original passes slideAlongEdge a twelfth argument, 20, that it doesn't have.
//
// Side effects: *x and *y, both written on a hit.

using namespace game;

namespace {

template <bool usesMask>
s32 slideOff(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    const Ptr<s32> box = (*shape).data();
    const bool wantsInside = (*shape).kind() == BOX_INSIDE_OUT;
    if (inBox(*x, *y, box) == wantsInside) return 0;
    const s32 left = box[0], top = box[1], right = left + box[2], bottom = top + box[3];
    const s32 sides[4][4] = {
        {left, top, left, bottom}, {left, bottom, right, bottom}, {right, bottom, right, top}, {right, top, left, top}};
    for (s32 side = 0; side < 4; side++) {
        if (usesMask && !(box[4] & (1 << side))) continue;
        const auto [x0, y0, x1, y1] = sides[side];
        const Slide result = slide(side, x0, y0, x1, y1, fromX, fromY, *x, *y);
        if (!result.hit) continue;
        *x = result.x;
        *y = result.y;
        break;
    }
    return 1;
}

}  // namespace

s32 game::slideOffBox(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    return slideOff<true>(fromX, fromY, x, y, shape);
}

namespace {

// Slides along the sides that are switched off too.
s32 slideOffBoxBroken(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    return slideOff<false>(fromX, fromY, x, y, shape);
}

}  // namespace

PORT(0x80120d88, slideOffBox, slideOffBoxBroken)
