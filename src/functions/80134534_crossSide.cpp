#include <algorithm>

#include "ported.h"
#include "registry.h"

// 80134534  s32 crossSide(s32 side, s32 x, s32 y, s32 toX, s32 toY, s32 ax, s32 ay, s32 bx, s32 by, s32* outX, s32* outY)
//
// Whether the line from a to b crosses one of the sides of a rectangle, and where. A side of kind 0 or 2 is upright, from (x, y) to (x, toY), and one of kind 1 or 3 lies, from (x, y) to (toX, y). The ends of both count as well. A line that is parallel to the side never crosses it, not even when it is on it. For any other kind the answer is no.
// Returns 1 and leaves the place at the two addresses, rounded towards a, or returns 0 and leaves b there. The products have 32 bits.
//
// Side effects: those two words.
//
// No session has called it.

using namespace game;

namespace {

template <bool within>
s32 cross(s32 side, s32 x, s32 y, s32 toX, s32 toY, s32 ax, s32 ay, s32 bx, s32 by, Ptr<s32> outX, Ptr<s32> outY) {
    const s32 dx = bx - ax, dy = by - ay;
    *outX = bx;
    *outY = by;
    if (side < 0 || side > 3) return 0;
    const bool upright = !(side & 1);
    if ((upright ? dx : dy) == 0) return 0;
    // How far along the line the side is, times both lengths, and where its ends are on the same scale.
    const s32 at = upright ? dy * (x - ax) : dx * (y - ay);
    const s32 begin = upright ? dx * (y - ay) : dy * (x - ax);
    const s32 end = upright ? dx * (toY - ay) : dy * (toX - ax);
    if (at < std::min(begin, end) || at > std::max(begin, end)) return 0;
    const s32 where = upright ? x : y, from = upright ? ax : ay, to = upright ? bx : by;
    if (within && (where < std::min(from, to) || where > std::max(from, to))) return 0;
    *outX = upright ? x : ax + divide(at, dy);
    *outY = upright ? ay + divide(at, dx) : y;
    return 1;
}

s32 crossSide(s32 side, s32 x, s32 y, s32 toX, s32 toY, s32 ax, s32 ay, s32 bx, s32 by, Ptr<s32> outX, Ptr<s32> outY) {
    return cross<true>(side, x, y, toX, toY, ax, ay, bx, by, outX, outY);
}

// Takes the line to go on for ever.
s32 crossSideBroken(s32 side, s32 x, s32 y, s32 toX, s32 toY, s32 ax, s32 ay, s32 bx, s32 by, Ptr<s32> outX, Ptr<s32> outY) {
    return cross<false>(side, x, y, toX, toY, ax, ay, bx, by, outX, outY);
}

}  // namespace

PORT(0x80134534, crossSide, crossSideBroken)
