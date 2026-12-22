#include "ported.h"
#include "registry.h"

// 801284e8  int testBitOf(const Bits* bits, s16 number, s16 copy)
//
// testBit (80128600h) with the copy given by the caller instead of read from the structure: returns 0 or 1, one bit out of 192, in three groups
// of 64 at +698h, +6b8h and +6d8h, each an array of 64-bit words that copy indexes. Within a word it is the number modulo 64.
//
// Side effects: none. $v1 is left with half of a 64-bit shift, which is not part of the result.

using namespace game;

namespace {

}  // namespace

s32 game::testBitOf(Ptr<u32> bits, s16 number, s16 copy) {
    const s32 group = number >= 128 ? 2 : number >= 64 ? 1 : 0;
    const Ptr<u32> word{bits.address() + 0x698 + group * 0x20 + copy * 8};
    return word[(number >> 5) & 1] >> (number & 31) & 1;
}

namespace {

// Takes the two halves of a word the wrong way round.
s32 testBitOfBroken(Ptr<u32> bits, s16 number, s16 copy) { return testBitOf(bits, number ^ 32, copy); }

}  // namespace

PORT(0x801284e8, testBitOf, testBitOfBroken)
