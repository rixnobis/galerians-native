#include "ported.h"
#include "registry.h"

// 8012c908  s32 dropLastEntry()
//
// Takes back the last entry fillEntry (8012c990h) has counted in the table claimEntry (8012ca08h) searches. The halfword at 801bc158h, the next entry to use, goes down by one, and the entry with that number is made empty: -1 for its number and 0 for the rest. The halfword at 801bc15ah, how many records addBlock (8012ccach) has copied, goes down
// by the entry's, the halfword at +8, and the word at 80191800h, how far the memory is used, back to where its block starts.
// With less than 6 in that halfword nothing is done, and -1 returned; otherwise 1. So the first five, the actors' own, stay.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <s16 kept>
s32 drop() {
    const u16 next = read<u16>(0x801bc158);
    if (s16(next) < kept) return -1;
    write<u16>(0x801bc158, next - 1);
    const Entry entry = c_entries[s16(next - 1)];
    const u16 records = entry.b();
    const u32 start = entry.start();
    entry.id() = -1;
    entry.a() = 0;
    entry.b() = 0;
    entry.start() = 0;
    entry.end() = 0;
    entry.e() = 0;
    write<u16>(0x801bc15a, read<u16>(0x801bc15a) - records);
    write<u32>(0x80191800, start);
    return 1;
}

s32 dropLastEntry() { return drop<6>(); }

// Drops the fifth, too.
s32 dropLastEntryBroken() { return drop<5>(); }

}  // namespace

PORT(0x8012c908, dropLastEntry, dropLastEntryBroken)
