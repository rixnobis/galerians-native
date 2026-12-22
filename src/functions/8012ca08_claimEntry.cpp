#include "ported.h"
#include "registry.h"

// 8012ca08  int claimEntry(Owner* owner, s16 id, s16 shared)
//
// Looks for id in a table of 13 entries of 24 bytes at 801bc7a0h, first match, the id being the signed halfword at the start of the entry.
// Returns 1 when it is there, 0 when it is not.
//   found, shared nonzero:      the entry's index goes to the halfword at owner+80h
//   found, shared zero:         the entry is copied to the owner's own one, id included, bar the halfwords at +2 and +10
//   not found, shared nonzero:  id is written to the entry whose index is the signed halfword at 801bc158h
//   not found, shared zero:     id is written to the owner's own entry
// The owner's own entry is the one after the index in the signed halfword at owner+0. The rest of a new entry is for the caller to
// fill, by the look of it: a cache of something loaded.
//
// Side effects: as listed.

using namespace game;

namespace {

struct Entry : View {
    static constexpr u32 c_size = 24;
    FIELD(s16, id, 0)
    FIELD(u32, a, 4)
    FIELD(u16, b, 8)
    FIELD(u32, c, 12)
    FIELD(u32, d, 16)
    FIELD(u32, e, 20)
};

struct Owner : View {
    static constexpr u32 c_size = 0x82;  // at least
    FIELD(s16, index, 0)
    FIELD(u16, entry, 0x80)
};

const Ptr<Entry> c_table{0x801bc7a0};

template <s32 own>
s32 claim(Ptr<Owner> owner, s16 id, s16 shared) {
    s32 index = 0;
    while (index < 13 && c_table[index].id() != id) index++;
    const Entry mine = c_table[(*owner).index() + own];
    if (index == 13) {
        const Entry target = shared ? c_table[read<s16>(0x801bc158)] : mine;
        target.id() = id;
        return 0;
    }
    if (shared) {
        (*owner).entry() = index;
        return 1;
    }
    const Entry found = c_table[index];
    mine.id() = s16(found.id());
    mine.a() = u32(found.a());
    mine.b() = u16(found.b());
    mine.c() = u32(found.c());
    mine.d() = u32(found.d());
    mine.e() = u32(found.e());
    return 1;
}

}  // namespace

s32 game::claimEntry(u32 owner, s16 id, s16 shared) { return claim<1>(Ptr<Owner>(owner), id, shared); }

namespace {

// Takes the owner's index as it is.
s32 claimEntryBroken(u32 owner, s16 id, s16 shared) { return claim<0>(Ptr<Owner>(owner), id, shared); }

}  // namespace

PORT(0x8012ca08, claimEntry, claimEntryBroken)
