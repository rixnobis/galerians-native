#include "ported.h"
#include "registry.h"

// 80190b84  void setMargin(u32 value)
//
// Sets the word at 801acb44h, how many sectors before its end a stream is stopped.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

void setMargin(u32 value) { write<u32>(0x801acb44, value); }
void setMarginBroken(u32 value) { write<u32>(0x801acb44, value + 1); }

}  // namespace

PORT(0x80190b84, setMargin, setMarginBroken)
