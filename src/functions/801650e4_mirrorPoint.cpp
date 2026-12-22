#include "ported.h"
#include "registry.h"

// 801650e4  void mirrorPoint(s32 x, s32 y, s32* outX, s32* outY)
//
// Mirrors a point at the line setMirror (8016508ch) was given: twice the nearest point of the line, less the point. The nearest one is worked out from the line's first point on, (x0, y0): along dx and dy, by the product of the way to the point with (dx, dy), divided by dx2 + dy2, each coordinate multiplied first and rounded toward zero. All with 32 bits.
//
// Side effects: the two words.

using namespace game;

namespace {

const Ptr<s32> c_mirror{0x801ccb10};

template <s32 times>
void reflect(s32 x, s32 y, Ptr<s32> outX, Ptr<s32> outY) {
    const s32 x0 = c_mirror[0], x1 = c_mirror[1], y0 = c_mirror[2], y1 = c_mirror[3], dx = c_mirror[4], dy = c_mirror[5], square = c_mirror[6];
    const s32 along = (x - x0) * (x1 - x0) + (y - y0) * (y1 - y0);
    const s32 nearestX = x0 + divide(along * dx, square), nearestY = y0 + divide(along * dy, square);
    *outX = nearestX + times * (nearestX - x);
    *outY = nearestY + times * (nearestY - y);
}

}  // namespace

void game::mirrorPoint(s32 x, s32 y, Ptr<s32> outX, Ptr<s32> outY) { reflect<1>(x, y, outX, outY); }

namespace {

// Stops at the line.
void mirrorPointBroken(s32 x, s32 y, Ptr<s32> outX, Ptr<s32> outY) { reflect<0>(x, y, outX, outY); }

}  // namespace

PORT(0x801650e4, mirrorPoint, mirrorPointBroken)
