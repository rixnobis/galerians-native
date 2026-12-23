#include "ported.h"
#include "registry.h"

// 8018f418  u32 failures()
//
// Returns the word at 801acb20h, how often playing sound from the disc has failed.
//
// Side effects: none.

using namespace game;

namespace {

u32 failures() { return read<u32>(0x801acb20); }
u32 failuresBroken() { return read<u32>(0x801acb20) + 1; }

}  // namespace

PORT(0x8018f418, failures, failuresBroken)
