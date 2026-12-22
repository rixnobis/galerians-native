#include "ported.h"
#include "registry.h"

// 8012c8a4  void clearEntries()
//
// Empties the table claimEntry (8012ca08h) hands out records of: the number of all 13 becomes -1 and the rest 0. The halfwords in front of it, at 801bc158h, become 5 and 0, and the word at 80191800h
// goes back to the one at 8019130ch, which so is where the memory for the entries starts.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void clear() {
    write<u16>(0x801bc158, 5);
    write<u16>(0x801bc15a, 0);
    write<u32>(0x80191800, read<u32>(0x8019130c));
    for (s32 i = 0; i < count; i++) {
        const Entry entry = c_entries[i];
        entry.id() = -1;
        entry.a() = 0;
        entry.b() = 0;
        entry.start() = 0;
        entry.end() = 0;
        entry.e() = 0;
    }
}

}  // namespace

void game::clearEntries() { clear<13>(); }

namespace {

// Misses the last one.
void clearEntriesBroken() { clear<12>(); }

}  // namespace

PORT(0x8012c8a4, clearEntries, clearEntriesBroken)
