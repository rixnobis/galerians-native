#include "ported.h"
#include "registry.h"

// 8012c990  int fillEntry(unused, u32 end, u32 e, u32 a, u32 b, s16 index)
//
// Fills entry `index` of the table claimEntry (8012ca08h) searches, all but its id: a goes to +4, the low half of b to +8, e to +14h, and end to +10h. The word at
// 80191800h, how far the memory these entries describe is used up, goes to +0ch and then becomes end. So the entry holds where its block starts and ends.
// From index 5 on it also adds one to the halfword at 801bc158h, where claimEntry looks for the next entry to use.
// Returns 1, or 0 without doing anything for an index of 13 or more. A negative one isn't caught.
//
// Side effects: the entry and those two.

using namespace game;

namespace {

template <s32 firstShared>
s32 fill(u32 end, u32 e, u32 a, u32 b, s16 index) {
    if (index >= 13) return 0;
    const Entry entry = c_entries[index];
    const u32 start = read<u32>(0x80191800);
    entry.a() = a;
    entry.b() = b;
    entry.end() = end;
    entry.e() = e;
    write<u32>(0x80191800, end);
    entry.start() = start;
    if (index >= firstShared) write<u16>(0x801bc158, read<u16>(0x801bc158) + 1);
    return 1;
}

}  // namespace

s32 game::fillTableEntry(u32 end, u32 e, u32 a, u32 b, s16 index) { return fill<5>(end, e, a, b, index); }

namespace {

s32 fillEntry(u32, u32 end, u32 e, u32 a, u32 b, s16 index) { return game::fillTableEntry(end, e, a, b, index); }

// Counts them from 4 on.
s32 fillEntryBroken(u32, u32 end, u32 e, u32 a, u32 b, s16 index) { return fill<4>(end, e, a, b, index); }

}  // namespace

PORT(0x8012c990, fillEntry, fillEntryBroken)
