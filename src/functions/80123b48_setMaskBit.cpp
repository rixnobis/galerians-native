#include "registry.h"

// 80123b48  void setMaskBit(s16 index, s16 bit, s16 on)
//
// Sets (on nonzero) or clears (on zero) one bit of entry `index` in an array of 16-bit masks at 801ae1f8h. Only the low 16 bits of
// `on` are looked at. The shift count is the low five bits of `bit`, so 16 to 31 changes nothing, and the entry is
// still written back.
//
// Side effects: that halfword. Returns nothing: $v0 is left with the bit in one case and its complement in the other.
// Nothing calls it by name, so there is no call site to check that against.

using namespace guest;

namespace {

const Ptr<u16> c_masks{0x801ae1f8};

void setMaskBit(s16 index, s16 bit, s16 on) {
    const u32 mask = 1u << (bit & 31);
    if (on) {
        c_masks[index] |= mask;
    } else {
        c_masks[index] &= ~mask;
    }
}

// Toggles instead of clearing.
void setMaskBitBroken(s16 index, s16 bit, s16 on) {
    const u32 mask = 1u << (bit & 31);
    if (on) {
        c_masks[index] |= mask;
    } else {
        c_masks[index] = c_masks[index] ^ mask;
    }
}

}  // namespace

PORT(0x80123b48, setMaskBit, setMaskBitBroken)
