#include "ported.h"
#include "registry.h"

// 8018fdfc  u32 lastMode()
//
// Returns the word at 801acba4h, the mode the drive said last it had.
//
// Side effects: none.

using namespace game;

namespace {

u32 lastMode() { return read<u32>(0x801acba4); }
u32 lastModeBroken() { return read<u32>(0x801acba4) + 1; }

}  // namespace

PORT(0x8018fdfc, lastMode, lastModeBroken)
