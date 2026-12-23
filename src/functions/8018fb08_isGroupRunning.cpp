#include "ported.h"
#include "registry.h"

// 8018fb08  u32 isGroupRunning()
//
// Returns the word at 801acb94h, whether a group of commands for the drive is being done.
//
// Side effects: none.

using namespace game;

namespace {

u32 isGroupRunning() { return read<u32>(0x801acb94); }
u32 isGroupRunningBroken() { return read<u32>(0x801acb94) + 1; }

}  // namespace

PORT(0x8018fb08, isGroupRunning, isGroupRunningBroken)
