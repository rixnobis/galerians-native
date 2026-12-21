#include "registry.h"

// 801218b0  int slideAlongEdge(int side, int x, int y, int endX, int endY,
//                              int fromX, int fromY, int toX, int toY, int* outX, int* outY)
//
// Tests a move from (fromX, fromY) to (toX, toY) against one side of an axis-aligned box and says where the move ends up.
// Sides 0 and 2 are the segment from (x, y) to (x, endY); sides 1 and 3 are the segment from (x, y) to (endX, y). Any other side is
// never touched. The two ends can come in either order. Touching an end of the segment, or starting or stopping on its line, counts as
// a hit; a move parallel to the segment never hits, even along it.
// Returns 1 on a hit, 0 otherwise. The output starts as the destination; on a hit the coordinate across the side goes back to where
// the move came from and the other one is kept, which makes the mover slide.
// Products are of differences, and wrap at 32 bits.
//
// Side effects: both outputs, always written.

using namespace guest;

namespace {

bool between(s32 value, s32 a, s32 b) { return a < b ? (a <= value && value <= b) : (b <= value && value <= a); }

template <bool eitherOrder>
s32 slide(s32 side, s32 x, s32 y, s32 endX, s32 endY, s32 fromX, s32 fromY, s32 toX, s32 toY, Ptr<s32> outX, Ptr<s32> outY) {
    const auto inside = [](s32 value, s32 a, s32 b) { return eitherOrder ? between(value, a, b) : (a <= value && value <= b); };
    const s32 dx = toX - fromX, dy = toY - fromY;
    const s32 alongX = dx * (y - fromY);
    const s32 alongY = dy * (x - fromX);
    *outX = toX;
    *outY = toY;
    if (side == 0 || side == 2) {
        if (dx == 0) return 0;
        if (!inside(alongY, alongX, dx * (endY - fromY))) return 0;
        if (!between(x, fromX, toX)) return 0;
        *outX = fromX;
        return 1;
    }
    if (side == 1 || side == 3) {
        if (dy == 0) return 0;
        if (!inside(alongX, alongY, dy * (endX - fromX))) return 0;
        if (!between(y, fromY, toY)) return 0;
        *outY = fromY;
        return 1;
    }
    return 0;
}

s32 slideAlongEdge(s32 side, s32 x, s32 y, s32 endX, s32 endY, s32 fromX, s32 fromY, s32 toX, s32 toY, Ptr<s32> outX,
                   Ptr<s32> outY) {
    return slide<true>(side, x, y, endX, endY, fromX, fromY, toX, toY, outX, outY);
}

// Wants the ends of the segment in order.
s32 slideAlongEdgeBroken(s32 side, s32 x, s32 y, s32 endX, s32 endY, s32 fromX, s32 fromY, s32 toX, s32 toY, Ptr<s32> outX,
                         Ptr<s32> outY) {
    return slide<false>(side, x, y, endX, endY, fromX, fromY, toX, toY, outX, outY);
}

}  // namespace

PORT(0x801218b0, slideAlongEdge, slideAlongEdgeBroken)
