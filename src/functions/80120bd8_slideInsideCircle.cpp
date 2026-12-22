#include "ported.h"
#include "registry.h"

// 80120bd8  s32 slideInsideCircle(s32 fromX, s32 fromY, s32* x, s32* y, const Shape* shape)
//
// slideAroundCircle (80120a28h) for a circle one has to stay in. When the place (*x, *y) is further from the middle than the radius, it is put back on the way to the middle: to where it was before, (fromX, fromY), by the distance, less 1, but not further out than the radius. Returns 1 then, and 0, with nothing changed, when it is inside or just on the edge.
//
// Side effects: those two words.
//
// No session had called it when this was written. The sessions 127 to 131 did.

using namespace game;

namespace {

template <s32 margin>
s32 slideInside(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    const Ptr<s32> circle = (*shape).data();
    const s32 dx = *x - circle[0], dy = *y - circle[1];
    const s32 distance = library::squareRoot0(dx * dx + dy * dy);
    if (distance <= circle[2]) return 0;
    const s32 oldX = fromX - circle[0], oldY = fromY - circle[1];
    s32 wanted = library::squareRoot0(oldX * oldX + oldY * oldY) - margin;
    if (wanted > circle[2]) wanted = circle[2];
    *x = circle[0] + dx * wanted / distance;
    *y = circle[1] + dy * wanted / distance;
    return 1;
}

s32 slideInsideCircle(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) { return slideInside<1>(fromX, fromY, x, y, shape); }

// Keeps the old distance as it is.
s32 slideInsideCircleBroken(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) { return slideInside<0>(fromX, fromY, x, y, shape); }

}  // namespace

PORT(0x80120bd8, slideInsideCircle, slideInsideCircleBroken)
