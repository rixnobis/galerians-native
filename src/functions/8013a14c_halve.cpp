#include "ported.h"
#include "registry.h"

// 8013a14c  u32 halve(u32 n)
//
// Returns an even number as it is. For an odd one returns ((n >> 1) + 1) >> 1, a quarter of it, rounded up. All without a sign.
// It was probably meant as the half rounded up twice, but the even case returns before anything is halved.
//
// Side effects: none.

using namespace game;

namespace {

}  // namespace

u32 game::halve(u32 n) { return n & 1 ? ((n >> 1) + 1) >> 1 : n; }

namespace {

// Halves the even ones.
u32 halveBroken(u32 n) { return n & 1 ? ((n >> 1) + 1) >> 1 : n >> 1; }

}  // namespace

PORT(0x8013a14c, halve, halveBroken)
