#include "ported.h"
#include "registry.h"

// 8012f70c  s16 dropFirstKind(Bank* banks)
//
// Drops the banks of the kind the first one has, as many as banksOfFirstKind (8012f808h) counts, from the first on: gives the library its samples back (SsVabClose) and clears the record (clearBank, 8012eddch) of each that has any, +2 not being negative. Returns how many.
// The count of banks at 80191e88h goes down by one for each, but not below 0, and the bytes in use at 80191e8ch by the words at +0ch and +18h of the record. But those have been cleared by then, so the bytes only go down for a bank that had no samples.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 less>
s16 drop(u32 banks) {
    const s16 count = banksOfFirstKind(banks);
    Ref<s16> known{0x80191e88};
    Ref<u32> used{0x80191e8c};
    for (s32 i = 0; i < count; i++) {
        const u32 bank = banks + i * 28;
        const s16 samples = read<s16>(bank + 2);
        if (samples >= 0) {
            library::vabClose(samples);
            clearBank(Ptr<Bank>(bank));
        }
        const s16 left = known - less;
        known = left < 0 ? s16(0) : left;
        used = used - read<u32>(bank + 12) - read<u32>(bank + 24);
    }
    return count;
}

}  // namespace

s16 game::dropFirstKind(u32 banks) { return drop<1>(banks); }

namespace {

// Doesn't count them down.
s16 dropFirstKindBroken(u32 banks) { return drop<0>(banks); }

}  // namespace

PORT(0x8012f70c, dropFirstKind, dropFirstKindBroken)
