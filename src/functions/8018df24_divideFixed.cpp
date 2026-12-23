#include "ported.h"
#include "registry.h"

// 8018df24  s32 divideFixed(s32 a, s32 b)
//
// A number in 4096ths divided by another: the first times 4096, of which 32 bits are kept, divided by the second, toward zero. There is no guard, so the result is what the processor gives: by 0, -1, or 1 when the number is below 0, and 80000000h stays that when it is divided by -1.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 below>
s32 quotient(s32 a, s32 b) {
    const s32 scaled = s32(u32(a) << 12);
    if (!b) return scaled < 0 ? below : -1;
    if (b == -1) return s32(0u - u32(scaled));
    return scaled / b;
}

s32 divideFixed(s32 a, s32 b) { return quotient<1>(a, b); }
s32 divideFixedBroken(s32 a, s32 b) { return quotient<-1>(a, b); }

}  // namespace

PORT(0x8018df24, divideFixed, divideFixedBroken)
