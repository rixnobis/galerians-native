#include "ported.h"
#include "registry.h"

// 8018f3e8  u32 noNameA()
//
// Returns 801acb28h, an address. Nothing calls it.
//
// Side effects: none.

using namespace game;

namespace {

u32 noNameA() { return 0x801acb28; }
u32 noNameABroken() { return 0x801acb28 + 4; }

}  // namespace

PORT(0x8018f3e8, noNameA, noNameABroken)
