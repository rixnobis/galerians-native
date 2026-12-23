#include "ported.h"
#include "registry.h"

// 8018f424  u32 lastSector()
//
// Returns the word at 801eb6d0h, the last sector of what is being played.
//
// Side effects: none.

using namespace game;

namespace {

u32 lastSector() { return read<u32>(0x801eb6d0); }
u32 lastSectorBroken() { return read<u32>(0x801eb6d0) + 1; }

}  // namespace

PORT(0x8018f424, lastSector, lastSectorBroken)
