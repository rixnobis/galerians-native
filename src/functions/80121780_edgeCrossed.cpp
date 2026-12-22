#include "ported.h"
#include "registry.h"

// 80121780  s32 edgeCrossed(const s32* edge, s32 count, const s32* ways, s32* place)
//
// Whether any of the ways, four words each, crosses an edge of four words, by crossesEdge (80121638h), and that only counts when its result is 1: for an edge along y it is the place, so there only a crossing at y 1 does. The place goes to the last argument, each one over the one before, so it is that of the last way that crosses and not of the nearest, though the function works out which one that is, by how far it is from
// the beginning of the edge. Nothing but whether there was one below 999999 comes of that: returns 1 or 0.
//
// Side effects: those two words.
//
// No session has called it.

using namespace game;

namespace {

template <s32 yes>
s32 crossed(Ptr<s32> edge, s32 count, Ptr<s32> ways, Ptr<s32> place) {
    const Stack stack(16);
    const Ptr<s32> at{stack.address()};
    s32 nearest = 999999;
    for (s32 i = 0; i < count; i++, ways = ways + 4) {
        if (crossesEdge(edge[0], edge[1], edge[2], edge[3], ways[0], ways[1], ways[2], ways[3], at, at + 1) != yes) continue;
        place[0] = s32(at[0]);
        place[1] = s32(at[1]);
        const s32 along = edge[2] == edge[0] ? at[1] - edge[1] : at[0] - edge[0];
        const s32 away = along < 0 ? -along : along;
        if (away < nearest) nearest = away;
    }
    return nearest != 999999;
}

s32 edgeCrossed(Ptr<s32> edge, s32 count, Ptr<s32> ways, Ptr<s32> place) { return crossed<1>(edge, count, ways, place); }

// Takes those that don't.
s32 edgeCrossedBroken(Ptr<s32> edge, s32 count, Ptr<s32> ways, Ptr<s32> place) { return crossed<0>(edge, count, ways, place); }

}  // namespace

PORT(0x80121780, edgeCrossed, edgeCrossedBroken)
