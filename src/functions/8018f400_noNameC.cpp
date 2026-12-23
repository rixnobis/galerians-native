#include "ported.h"
#include "registry.h"

// 8018f400  u32 noNameC()
//
// Returns 801acb28h, an address. Nothing calls it.
//
// Side effects: none.

using namespace game;

namespace {

u32 noNameC() { return 0x801acb28; }
u32 noNameCBroken() { return 0x801acb28 + 4; }

}  // namespace

PORT(0x8018f400, noNameC, noNameCBroken)
