#include "ported.h"
#include "registry.h"

// 8014c4a4  void stepToward(const int* from, const int* to, s16* out, int steps)
//
// Three coordinates: out[i] = from[i] + (to[i] - from[i]) / steps, the division rounding toward zero, and the result cut to 16 bits. from and to are words and out
// halfwords. Traps on zero steps.
//
// Side effects: the three halfwords. Returns nothing.

using namespace game;

namespace {

template <s32 extra>
void step(Ptr<s32> from, Ptr<s32> to, Ptr<u16> out, s32 steps) {
    for (s32 i = 0; i < 3; i++) out[i] = u16(from[i] + divide(to[i] - from[i] + extra, steps));
}

}  // namespace

void game::stepToward(Ptr<s32> from, Ptr<s32> to, Ptr<u16> out, s32 steps) { step<0>(from, to, out, steps); }

namespace {

// Is off by one before dividing.
void stepTowardBroken(Ptr<s32> from, Ptr<s32> to, Ptr<u16> out, s32 steps) { step<1>(from, to, out, steps); }

}  // namespace

PORT(0x8014c4a4, stepToward, stepTowardBroken)
