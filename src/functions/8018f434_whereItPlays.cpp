#include "ported.h"
#include "registry.h"

// 8018f434  u32 whereItPlays()
//
// Returns what 8018fe94h does.
//
// 8018fe94  u32 lastPlace()
//
// Returns the word at 801acb30h, the sector the drive said last it was at.
//
// Side effects: none in either.

using namespace game;

namespace {

template <u32 more>
u32 place() { return read<u32>(0x801acb30) + more; }

u32 lastPlace() { return place<0>(); }
u32 lastPlaceBroken() { return place<1>(); }
u32 whereItPlays() { return lastPlace(); }
u32 whereItPlaysBroken() { return lastPlaceBroken(); }

}  // namespace

PORT(0x8018fe94, lastPlace, lastPlaceBroken)
PORT(0x8018f434, whereItPlays, whereItPlaysBroken)
