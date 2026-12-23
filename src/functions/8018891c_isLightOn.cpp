#include "ported.h"
#include "registry.h"

// 8018891c  s32 isLightOn(s32 light)
//
// Returns the word for one of the three lights at 801acaach, which switchLight (80188860h) sets.
//
// Side effects: none.

using namespace game;

namespace {

s32 isLightOn(s32 light) { return read<s32>(0x801acaac + light * 4); }
s32 isLightOnBroken(s32 light) { return read<s32>(0x801acab0 + light * 4); }

}  // namespace

PORT(0x8018891c, isLightOn, isLightOnBroken)
