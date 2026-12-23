#include "ported.h"
#include "registry.h"

// 8018ed44  u32 emptyText()
//
// Returns 801acac4h, an address. Nothing calls it.
//
// Side effects: none.

using namespace game;

namespace {

u32 emptyText() { return 0x801acac4; }
u32 emptyTextBroken() { return 0x801acac4 + 4; }

}  // namespace

PORT(0x8018ed44, emptyText, emptyTextBroken)
