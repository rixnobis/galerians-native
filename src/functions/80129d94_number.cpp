#include "ported.h"
#include "registry.h"

// 80129d94  s32 number(const char* text)
//
// The C library's atoi, and nothing else.
//
// Side effects: none.

using namespace game;

namespace {

s32 number(u32 text) { return library::stringToNumber(text); }

// Skips the first character.
s32 numberBroken(u32 text) { return library::stringToNumber(text + 1); }

}  // namespace

PORT(0x80129d94, number, numberBroken)
