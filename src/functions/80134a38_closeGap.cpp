#include "ported.h"
#include "registry.h"

// 80134a38  void closeGap(Scene* scene, s16 from)
//
// Moves the entries of the list at +7a4h of the scene behind a position down by one, over the one at that position. The halfword at +7f6h, which says how many there are, stays, and the last of them gets the halfword behind the list. Nothing for a position that is as high as that.
//
// Side effects: the list. Returns nothing.

using namespace game;

namespace {

template <s32 less>
void close(u32 scene, s16 from) {
    const Ptr<u16> list{scene + 0x7a4};
    const s16 count = read<s16>(scene + 0x7f6);
    for (s32 i = from; i < count - less; i++) list[i] = u16(list[i + 1]);
}

}  // namespace

void game::closeGap(u32 scene, s16 from) { close<0>(scene, from); }

namespace {

// Leaves the last one.
void closeGapBroken(u32 scene, s16 from) { close<1>(scene, from); }

}  // namespace

PORT(0x80134a38, closeGap, closeGapBroken)
