#include "ported.h"
#include "registry.h"

// 80135064  s16 selectedValue()
//
// Returns the signed halfword at +2 of one of the 8-byte records at 801c00f0h, the one whose index is the signed halfword at 801c0108h. The
// index is not checked.
//
// Side effects: none.

using namespace game;

namespace {

s16 value(u32 offset) { return read<s16>(0x801c00f0 + read<s16>(0x801c0108) * 8 + offset); }

}  // namespace

s16 game::selectedValue() { return value(2); }

namespace {

// Reads the halfword before.
s16 selectedValueBroken() { return value(0); }

}  // namespace

PORT(0x80135064, selectedValue, selectedValueBroken)
