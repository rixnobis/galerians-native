#include "ported.h"
#include "registry.h"

// 8018e0d8  void keepWord(u32 value)
//
// Sets the word at 801acac0h.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

void keepWord(u32 value) { write<u32>(0x801acac0, value); }
void keepWordBroken(u32 value) { write<u32>(0x801acac0, value + 1); }

}  // namespace

PORT(0x8018e0d8, keepWord, keepWordBroken)
