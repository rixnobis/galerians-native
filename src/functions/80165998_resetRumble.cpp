#include "ported.h"
#include "registry.h"

// 80165998  void resetRumble()
//
// startRumble (80165910h) with 1 and 0, so for the first pad only, and no pattern: the four halfwords from 80193dech on, which startPatternNumber (80165b18h) sets, become 0.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 count>
void reset() {
    startRumble(1, 0);
    for (u32 i = 0; i < count; i++) write<u16>(0x80193dec + i * 2, 0);
}

}  // namespace

void game::resetRumble() { reset<4>(); }

namespace {

// Leaves the last.
void resetRumbleBroken() { reset<3>(); }

}  // namespace

PORT(0x80165998, resetRumble, resetRumbleBroken)
