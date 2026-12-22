#include "ported.h"
#include "registry.h"

// 80121344  int touchesShape(int x, int y, int count, const Shape* shapes)
//
// Shape is 12 bytes: a kind, a pointer to its data, and a word this function doesn't use. Returns 1 as soon as the point is where one
// of the shapes does not want it, 0 when none objects or count is not positive.
//   kind 0  outside of a box          kind 1  inside of a box, edges included
//   kind 2  inside of a triangle or on its border, by pointInTriangle (801232b8h)
//   kind 3  a circle: strictly inside when its radius is less than the word at 80191264h, and strictly outside otherwise. So the word is
//           the limit above which a circle is a wall around the floor and not a pillar on it. Distances are compared squared.
// Any other kind is skipped. Everything is signed and wraps at 32 bits.
//
// Side effects: none.

using namespace game;

namespace {

template <bool walls>
s32 touches(s32 x, s32 y, s32 count, Ptr<Shape> shapes) {
    for (s32 i = 0; i < count; i++) {
        const Shape shape = shapes[i];
        const Ptr<s32> data = shape.data();
        bool hit = false;
        switch (shape.kind()) {
            case BOX_INSIDE_OUT:
                hit = !inBox(x, y, data);
                break;
            case BOX:
                hit = inBox(x, y, data);
                break;
            case TRIANGLE:
                hit = triangleTest({x, y}, {data[0], data[1]}, {data[2], data[3]}, {data[4], data[5]}) == INSIDE;
                break;
            case CIRCLE: {
                const s32 dx = x - data[0], dy = y - data[1], radius = data[2];
                const s32 distance = dx * dx + dy * dy;
                const bool pillar = !walls || radius < read<s32>(0x80191264);
                hit = pillar ? distance < radius * radius : distance > radius * radius;
                break;
            }
        }
        if (hit) return 1;
    }
    return 0;
}

}  // namespace

s32 game::touchesShape(s32 x, s32 y, s32 count, Ptr<Shape> shapes) { return touches<true>(x, y, count, shapes); }

namespace {

// Takes every circle for a pillar.
s32 touchesShapeBroken(s32 x, s32 y, s32 count, Ptr<Shape> shapes) { return touches<false>(x, y, count, shapes); }

}  // namespace

PORT(0x80121344, touchesShape, touchesShapeBroken)
