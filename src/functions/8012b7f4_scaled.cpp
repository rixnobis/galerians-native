#include "ported.h"
#include "registry.h"

// 8012b7f4  s32 scaled(s32 kind, s32 value)
//
// Multiplies a value by the word of its kind in a table at 801917a4h.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 further>
s32 multiply(s32 kind, s32 value) { return value * read<s32>(0x801917a4 + (kind + further) * 4); }

}  // namespace

s32 game::scaled(s32 kind, s32 value) { return multiply<0>(kind, value); }

namespace {

// Takes the next kind.
s32 scaledBroken(s32 kind, s32 value) { return multiply<1>(kind, value); }

}  // namespace

PORT(0x8012b7f4, scaled, scaledBroken)
