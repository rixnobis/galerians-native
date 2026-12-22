#include "ported.h"
#include "registry.h"

// 80120fd0  int slideOffTriangle(int fromX, int fromY, int* x, int* y, const Shape* shape)
//
// For a shape of kind 2, a triangle: returns 0 and changes nothing when (*x, *y) is outside, by pointInTriangle (801232b8h). Otherwise returns 1, and
// replaces the move from (fromX, fromY) by its projection on the edge from the second point to the third:
// from + edge * (move . edge) / (edge . edge). So that edge is the one there is to run into.
// The factors are doubled along the way, which cancels out: per axis it is edge * (2 * (2 move . 2 edge)) / (2 * (2 edge . 2 edge)), all of
// it at 32 bits with wrapping, one division rounding toward zero. An edge of no length traps.
//
// Side effects: *x and *y.

using namespace game;

namespace {

template <u32 edgeStart>
s32 slideOff(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    const Ptr<Point> points{(*shape).data().address()};
    const Vector to{*x, *y};
    const Vector corners[3] = {points[0].value(), points[1].value(), points[2].value()};
    if (triangleTest(to, corners[0], corners[1], corners[2]) != INSIDE) return 0;
    const Vector start = corners[edgeStart], end = corners[edgeStart + 1];
    const Vector edge{end.x - start.x, end.y - start.y};
    const s32 along = ((to.x - fromX) * 2 * (edge.x * 2) + (to.y - fromY) * 2 * (edge.y * 2)) * 2;
    const s32 length = (edge.x * 2 * (edge.x * 2) + edge.y * 2 * (edge.y * 2)) * 2;
    const s32 moveX = divide(edge.x * along, length), moveY = divide(edge.y * along, length);
    *x = fromX + moveX;
    *y = fromY + moveY;
    return 1;
}

}  // namespace

s32 game::slideOffTriangle(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    return slideOff<1>(fromX, fromY, x, y, shape);
}

namespace {

// Runs into the edge from the first point to the second.
s32 slideOffTriangleBroken(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    return slideOff<0>(fromX, fromY, x, y, shape);
}

}  // namespace

PORT(0x80120fd0, slideOffTriangle, slideOffTriangleBroken)
