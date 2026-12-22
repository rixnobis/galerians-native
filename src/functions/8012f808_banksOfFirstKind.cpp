#include "ported.h"
#include "registry.h"

// 8012f808  s32 banksOfFirstKind(const Bank* banks)
//
// Counts how many banks from the first one on have the same kind as it, the signed halfword at +0 of the 28 bytes, up to 15. Returns 0 when the halfword at 80191e88h says that there are no banks.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 most>
s32 count(u32 banks) {
    if (!read<u16>(0x80191e88)) return 0;
    const s16 kind = read<s16>(banks);
    s32 same = 0;
    while (same < most && read<s16>(banks + same * 28) == kind) same++;
    return same;
}

}  // namespace

s32 game::banksOfFirstKind(u32 banks) { return count<15>(banks); }

namespace {

s32 banksOfFirstKindBroken(u32 banks) { return count<14>(banks); }

}  // namespace

PORT(0x8012f808, banksOfFirstKind, banksOfFirstKindBroken)
