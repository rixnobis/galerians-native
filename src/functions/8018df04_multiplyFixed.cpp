#include "ported.h"
#include "registry.h"

// 8018df04  s32 multiplyFixed(s32 a, s32 b)
//
// The product of two numbers in 4096ths: all 64 bits of it shifted right by 12, and 32 bits of that.
//
// Side effects: none.

using namespace game;

namespace {

template <s64 more>
s32 product(s32 a, s32 b) { return s32((s64(a) * b + more) >> 12); }

s32 multiplyFixed(s32 a, s32 b) { return product<0>(a, b); }

// Rounds.
s32 multiplyFixedBroken(s32 a, s32 b) { return product<2048>(a, b); }

}  // namespace

PORT(0x8018df04, multiplyFixed, multiplyFixedBroken)
