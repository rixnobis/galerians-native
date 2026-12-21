#include "registry.h"

// 80128600  int testBit(const Bits* bits, s16 number)
//
// Returns 0 or 1: one bit out of 192, kept as three groups of 64. The structure starts with a 32-bit index that says which copy of
// the bits is current. Group 0 (numbers under 64) is an array of 64-bit words at +698h, group 1 (64 to 127) at +6b8h,
// group 2 (128 and up) at +6d8h, and the index picks the word in each. The arrays are 32 bytes apart, so there is room for four copies.
// Within a word the bit is the number modulo 64, for numbers out of range too: 192 reads bit 0 of group 2 and
// -1 reads bit 63 of group 0.
//
// Side effects: none. $v1 is left with half of a 64-bit shift, which is not part of the result.

using namespace guest;

namespace {

struct Bits : View {
    static constexpr u32 c_size = 0x6f8;  // at least
    FIELD(s32, current, 0)
    FIELD_ARRAY(u32, groups, 0x698)
};

s32 bit(Ptr<Bits> bits, s32 current, s16 number) {
    const s32 group = number >= 128 ? 2 : number >= 64 ? 1 : 0;
    const Ptr<u32> word = (*bits).groups() + group * 8 + current * 2;
    const u32 n = number & 63;
    return (word[n >> 5] >> (n & 31)) & 1;
}

s32 testBit(Ptr<Bits> bits, s16 number) { return bit(bits, (*bits).current(), number); }

// Always looks at the first copy.
s32 testBitBroken(Ptr<Bits> bits, s16 number) { return bit(bits, 0, number); }

}  // namespace

PORT(0x80128600, testBit, testBitBroken)
