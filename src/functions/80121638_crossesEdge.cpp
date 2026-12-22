#include "ported.h"
#include "registry.h"

// 80121638  s32 crossesEdge(s32 ax, s32 ay, s32 bx, s32 by, s32 fromX, s32 fromY, s32 toX, s32 toY, s32* x, s32* y)
//
// Where a way from one place to another crosses an edge from a to b that is parallel to an axis: to y when ax and bx are the same, and else to x, whatever the heights are. It has to go from one side of the edge to the other, without beginning or ending on it, and to cross it between its ends, without them.
// Then the place goes to the last two addresses, and the result isn't zero: 1 for an edge along x, and for one along y the y of the place itself. So for one that is crossed at y 0 the result says that it isn't. I take that for a mistake. Otherwise what goes there is the end of the way, and the result is 0.
//
// Side effects: those two words.
//
// No session has called it.

using namespace game;

namespace {

template <bool always1>
s32 crosses(s32 ax, s32 ay, s32 bx, s32 by, s32 fromX, s32 fromY, s32 toX, s32 toY, Ptr<s32> x, Ptr<s32> y) {
    if (ax == bx) {
        if ((fromX - bx) * (toX - bx) < 0) {
            const s32 at = fromY + (toY - fromY) * (bx - fromX) / (toX - fromX);
            *x = bx;
            *y = at;
            if ((at - ay) * (at - by) < 0) return always1 ? 1 : at;
        }
    } else if ((fromY - ay) * (toY - by) < 0) {
        const s32 at = fromX + (toX - fromX) * (ay - fromY) / (toY - fromY);
        *x = at;
        *y = ay;
        if ((at - ax) * (at - bx) < 0) return 1;
    }
    *x = toX;
    *y = toY;
    return 0;
}

}  // namespace

s32 game::crossesEdge(s32 ax, s32 ay, s32 bx, s32 by, s32 fromX, s32 fromY, s32 toX, s32 toY, Ptr<s32> x, Ptr<s32> y) {
    return crosses<false>(ax, ay, bx, by, fromX, fromY, toX, toY, x, y);
}

namespace {

// Returns 1 for both.
s32 crossesEdgeBroken(s32 ax, s32 ay, s32 bx, s32 by, s32 fromX, s32 fromY, s32 toX, s32 toY, Ptr<s32> x, Ptr<s32> y) {
    return crosses<true>(ax, ay, bx, by, fromX, fromY, toX, toY, x, y);
}

}  // namespace

PORT(0x80121638, crossesEdge, crossesEdgeBroken)
