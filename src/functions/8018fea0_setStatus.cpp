#include "ported.h"
#include "registry.h"

// 8018fea0  void setStatus(u32 value)
//
// Sets the word at 801acb98h, what the drive said last about itself.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

void setStatus(u32 value) { write<u32>(0x801acb98, value); }
void setStatusBroken(u32 value) { write<u32>(0x801acb98, value + 1); }

}  // namespace

PORT(0x8018fea0, setStatus, setStatusBroken)
