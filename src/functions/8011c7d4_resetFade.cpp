#include "ported.h"
#include "registry.h"

// 8011c7d4  void resetFade()
//
// Five halfwords from 801acc40h on, what startFade (8011cdach) and those it starts work with: where the brightness of the screen goes, and what it is, are 255, then 10, and two zeroes.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u16 third>
void reset() {
    constexpr u16 values[] = {255, 255, third, 0, 0};
    for (u32 i = 0; i < 5; i++) write<u16>(0x801acc40 + i * 2, values[i]);
}

}  // namespace

void game::resetFade() { reset<10>(); }

namespace {

// Another number.
void resetFadeBroken() { reset<11>(); }

}  // namespace

PORT(0x8011c7d4, resetFade, resetFadeBroken)
