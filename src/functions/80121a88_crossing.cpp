#include "ported.h"
#include "registry.h"

// 80121a88  s32 crossing(s16 x0, s16 y0, s16 x1, s16 y1, s16 ax, s16 ay, s16 bx, s16 by, s16* outX, s16* outY)
//
// Where the side of a box from (x0, y0) to (x1, y1), which is parallel to one of the axes, is crossed by the way from a to b. Puts the place in the two halfwords, or b itself when there is no crossing.
// The side is taken for one along y when x0 and x1 are equal, and for one along x otherwise. a and b have to be on opposite sides of it, neither on it, and the place, by the division rounded toward zero, strictly between the
// two ends. For a side along x, b is compared with y1 where a is compared with y0, which only makes a difference for a side that isn't straight; then a division by zero is possible, and traps.
// Returns 0 without a crossing. With one it returns 1 for a side along x, but for a side along y it returns y1: the branch goes past the instruction that sets the 1. So a side along y that ends at
// y1 = 0 is crossed without the callers noticing, if they only test for zero.
//
// Side effects: the two halfwords.

using namespace game;

namespace {

template <bool fixed>
Crossing cross(s16 x0, s16 y0, s16 x1, s16 y1, s16 ax, s16 ay, s16 bx, s16 by) {
    if (x0 == x1) {
        if ((ax - x1) * (bx - x1) < 0) {
            const s16 y = ay + divide((by - ay) * (x1 - ax), bx - ax);
            if ((y - y0) * (y - y1) < 0) return {fixed ? 1 : y1, x0, y};
        }
    } else if ((ay - y0) * (by - y1) < 0) {
        const s16 x = ax + divide((bx - ax) * (y0 - ay), by - ay);
        if ((x - x0) * (x - x1) < 0) return {1, x, y0};
    }
    return {0, bx, by};
}

s32 store(const Crossing& found, Ptr<s16> outX, Ptr<s16> outY) {
    *outX = found.x;
    *outY = found.y;
    return found.result;
}

s32 crossing(s16 x0, s16 y0, s16 x1, s16 y1, s16 ax, s16 ay, s16 bx, s16 by, Ptr<s16> outX, Ptr<s16> outY) {
    return store(cross<false>(x0, y0, x1, y1, ax, ay, bx, by), outX, outY);
}

// Returns 1 for both.
s32 crossingBroken(s16 x0, s16 y0, s16 x1, s16 y1, s16 ax, s16 ay, s16 bx, s16 by, Ptr<s16> outX, Ptr<s16> outY) {
    return store(cross<true>(x0, y0, x1, y1, ax, ay, bx, by), outX, outY);
}

}  // namespace

Crossing game::crossingOf(s16 x0, s16 y0, s16 x1, s16 y1, s16 ax, s16 ay, s16 bx, s16 by) { return cross<false>(x0, y0, x1, y1, ax, ay, bx, by); }

PORT(0x80121a88, crossing, crossingBroken)
