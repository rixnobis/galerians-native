#include "ported.h"
#include "registry.h"

// 8018f40c  u32 loudness()
//
// Returns the word at 801acb70h, how loud all sound from the disc is at the moment.
//
// Side effects: none.

using namespace game;

namespace {

u32 loudness() { return read<u32>(0x801acb70); }
u32 loudnessBroken() { return read<u32>(0x801acb70) + 1; }

}  // namespace

PORT(0x8018f40c, loudness, loudnessBroken)
