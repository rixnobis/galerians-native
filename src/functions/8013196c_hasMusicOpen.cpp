#include "ported.h"
#include "registry.h"

// 8013196c  s32 hasMusicOpen(const Bank* banks, s16 which)
//
// Whether the number of its music in a bank, the signed halfword at +14h, isn't negative: 1 or 0.
//
// Side effects: none.
//
// No session has called it.

using namespace game;

namespace {

template <s16 least>
s32 has(u32 banks, s16 which) { return read<s16>(banks + which * 28 + 20) >= least; }

}  // namespace

s32 game::hasMusicOpen(u32 banks, s16 which) { return has<0>(banks, which); }

namespace {

// Not for number 0.
s32 hasMusicOpenBroken(u32 banks, s16 which) { return has<1>(banks, which); }

}  // namespace

PORT(0x8013196c, hasMusicOpen, hasMusicOpenBroken)
