#include "ported.h"
#include "registry.h"

// 80123ad0  void resetEffects()
//
// Puts a number of things that go on in a room back to their beginning:
//   setHitSource(0, -1), see below             resetCounter (801251f4h)
//   the halfword requestShade (801239f8h) sets, at 801adc88h, to 1, and the one after, that startEffect (80124624h) looks at, to 0
//   raiseFlag, see below                       the halfwords at 801adc84h and 801adc86h to 0
//   the ten halfwords at 801ae1f8h to -1
//
// 8013d8c8  void setHitSource(u32 a, u16 b)
//
// Stores the word at 801c1758h and the halfword at 801c175ch. The name is a guess, nothing here says what they are.
//
// 801239e8  void raiseFlag()
//
// Sets the halfword at 801adc80h to 1.
//
// Side effects: those. None of them returns anything.

using namespace game;

namespace {

}  // namespace

void game::setHitSource(u32 a, u16 b) {
    write<u32>(0x801c1758, a);
    write<u16>(0x801c175c, b);
}

namespace {

// Swaps them.
void setHitSourceBroken(u32 a, u16 b) { setHitSource(b, a); }

void raiseFlag() { write<u16>(0x801adc80, 1); }

// Adds one.
void raiseFlagBroken() { write<u16>(0x801adc80, read<u16>(0x801adc80) + 1); }

template <s32 count>
void reset() {
    setHitSource(0, 0xffff);
    resetCounter();
    write<u16>(0x801adc88, 1);
    write<u16>(0x801adc8a, 0);
    raiseFlag();
    write<u16>(0x801adc84, 0);
    write<u16>(0x801adc86, 0);
    for (s32 i = 0; i < count; i++) write<u16>(0x801ae1f8 + i * 2, 0xffff);
}

}  // namespace

void game::resetEffects() { reset<10>(); }

namespace {

// Misses the last of the ten.
void resetEffectsBroken() { reset<9>(); }

}  // namespace

PORT(0x8013d8c8, setHitSource, setHitSourceBroken)
PORT(0x801239e8, raiseFlag, raiseFlagBroken)
PORT(0x80123ad0, resetEffects, resetEffectsBroken)
