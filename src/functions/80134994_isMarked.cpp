#include "ported.h"
#include "registry.h"

// 80134994  bool isMarked(const Bits* bits, s32 number)
//
// Tells whether a bit is set in the 64 bits at +6f8h of the structure, the number modulo 64. They are behind the three sets of testBit (80128600h), and there is only one copy.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 most>
u32 test(u32 bits, s32 number) {
    const s32 bit = number & (most - 1);
    return read<u32>(bits + 0x6f8 + bit / 32 * 4) >> (bit % 32) & 1;
}

}  // namespace

u32 game::isMarked(u32 bits, s32 number) { return test<64>(bits, number); }

namespace {

// Only knows the first 32.
u32 isMarkedBroken(u32 bits, s32 number) { return test<32>(bits, number); }

}  // namespace

PORT(0x80134994, isMarked, isMarkedBroken)
