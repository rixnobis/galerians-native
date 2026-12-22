#include "ported.h"
#include "registry.h"

// 8012b7a8  s32 unscaled(s32 kind, s32 value)
//
// The other way round from scaled (8012b7f4h): divides a value by the word of its kind in the table at 801917a4h, towards zero. A zero there would stop the game; the first three are 4, 2 and 1, and what follows them looks like something else.
//
// Side effects: none.
//
// No session has called it.

using namespace game;

namespace {

template <s32 further>
s32 divide(s32 kind, s32 value) { return value / read<s32>(0x801917a4 + (kind + further) * 4); }

s32 unscaled(s32 kind, s32 value) { return divide<0>(kind, value); }

// Takes the next kind.
s32 unscaledBroken(s32 kind, s32 value) { return divide<1>(kind, value); }

}  // namespace

PORT(0x8012b7a8, unscaled, unscaledBroken)
