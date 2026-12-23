#include "ported.h"
#include "registry.h"

// 8018f3f4  u32 noNameB()
//
// Returns 801acb28h, an address. Nothing calls it.
//
// Side effects: none.

using namespace game;

namespace {

u32 noNameB() { return 0x801acb28; }
u32 noNameBBroken() { return 0x801acb28 + 4; }

}  // namespace

PORT(0x8018f3f4, noNameB, noNameBBroken)
