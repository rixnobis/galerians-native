#include "ported.h"
#include "registry.h"

// 8012ee04  u32 sizeOfItem(const u32* offsets, s16 index, s16 count, u32 end)
//
// In a table of offsets with zeros for the items that aren't there, returns the size of an item: the next offset that isn't zero, or end when there is none before
// count, less the item's own. The own one isn't checked for zero. With an index of count or more it reads on past the table.
//
// Side effects: none.

using namespace game;

namespace {

template <bool skipsHoles>
u32 size(Ptr<u32> offsets, s16 index, s16 count, u32 end) {
    u32 next = end;
    for (s32 i = index + 1; i != count; i++) {
        next = offsets[i];
        if (next || !skipsHoles) break;
        next = end;
    }
    return next - offsets[index];
}

}  // namespace

u32 game::sizeOfItem(Ptr<u32> offsets, s16 index, s16 count, u32 end) { return size<true>(offsets, index, count, end); }

namespace {

// Takes the next offset even when it is zero.
u32 sizeOfItemBroken(Ptr<u32> offsets, s16 index, s16 count, u32 end) { return size<false>(offsets, index, count, end); }

}  // namespace

PORT(0x8012ee04, sizeOfItem, sizeOfItemBroken)
