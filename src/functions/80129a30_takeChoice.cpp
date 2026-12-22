#include "ported.h"
#include "registry.h"

// 80129a30  s32 takeChoice(s16 which)
//
// Asks whether a text was left with this answer, by the two of choiceMade (80129a84h), or with any for -1. If it was, both bits are cleared, so it says so once, and the result is 1; otherwise it is 0.
//
// Side effects: the halfword at 801afed8h.
//
// No session had called it when this was written. Session 133 did.

using namespace game;

namespace {

template <u16 both>
s32 take(s16 which) {
    if ((read<u32>(0x801afed8) & 10) != 10) return 0;
    if (which != -1 && which != read<s16>(0x801aff50)) return 0;
    write<u16>(0x801afed8, read<u16>(0x801afed8) & ~both);
    return 1;
}

}  // namespace

s32 game::takeChoice(s16 which) { return take<10>(which); }

namespace {

// Clears one of them.
s32 takeChoiceBroken(s16 which) { return take<8>(which); }

}  // namespace

PORT(0x80129a30, takeChoice, takeChoiceBroken)
