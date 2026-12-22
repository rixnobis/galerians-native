#include "ported.h"
#include "registry.h"

// 80120a28  int slideAroundCircle(int fromX, int fromY, int* x, int* y, const Shape* shape)
//
// For a shape of kind 3, a circle, taken as something to keep out of: returns 0 and changes nothing when (*x, *y) is at its radius or farther from the centre. Otherwise returns 1
// and pushes the point out along the line from the centre through it, to as far from the centre as (fromX, fromY) was plus one, or to the radius if that is more. So the mover goes
// around. Distances are whole numbers from the library's SquareRoot0; per axis the new place is centre + difference * wanted / distance, 32 bits, rounding toward zero.
// A point right on the centre traps.
//
// Side effects: *x and *y.

using namespace game;

namespace {

template <s32 margin>
s32 slideAround(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    const Ptr<s32> circle = (*shape).data();
    const s32 dx = *x - circle[0], dy = *y - circle[1];
    const s32 distance = library::squareRoot0(dx * dx + dy * dy);
    if (distance >= circle[2]) return 0;
    const s32 oldX = fromX - circle[0], oldY = fromY - circle[1];
    s32 wanted = library::squareRoot0(oldX * oldX + oldY * oldY) + margin;
    if (wanted < circle[2]) wanted = circle[2];
    const s32 moveX = divide(dx * wanted, distance), moveY = divide(dy * wanted, distance);
    *x = circle[0] + moveX;
    *y = circle[1] + moveY;
    return 1;
}

}  // namespace

s32 game::slideAroundCircle(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    return slideAround<1>(fromX, fromY, x, y, shape);
}

namespace {

// Keeps the old distance as it is.
s32 slideAroundCircleBroken(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    return slideAround<0>(fromX, fromY, x, y, shape);
}

}  // namespace

PORT(0x80120a28, slideAroundCircle, slideAroundCircleBroken)
