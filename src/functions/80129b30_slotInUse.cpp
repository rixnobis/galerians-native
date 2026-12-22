#include "ported.h"
#include "registry.h"

// 80129b30  s16 slotInUse()
//
// The halfword at 80191444h is a number of one of the 16 bits at 801acb64h, or -1. Returns the number while its bit is set. When it isn't any more the halfword becomes -1, and the result is 0, as for -1. For number 0 the result is 0 in any case.
//
// Side effects: that halfword.
//
// No session has called it.

using namespace game;

namespace {

template <u32 bits>
s16 inUse() {
    const Ref<s16> slot{0x80191444};
    if (slot == -1) return 0;
    if (read<s16>(bits) >> (slot & 31) & 1) return slot;
    write<u16>(slot.address(), 0xffff);
    return 0;
}

s16 slotInUse() { return inUse<0x801acb64>(); }

// Looks at other bits.
s16 slotInUseBroken() { return inUse<0x801acb66>(); }

}  // namespace

PORT(0x80129b30, slotInUse, slotInUseBroken)
