#include "ported.h"
#include "registry.h"

// 8012e3a8  void resetNumbers()
//
// For each of the four actors clears bit 12 of its flags and sets four halfwords, of the eight bytes it has at 801b24f8h, to 68, 71, 74 and 77. What the four numbers are isn't visible from here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 step>
void reset() {
    for (s32 i = 0; i < 4; i++) {
        c_actors[i].flags() &= ~0x1000u;
        for (s32 k = 0; k < 4; k++) write<u16>(0x801b24f8 + i * 8 + k * 2, 68 + k * step);
    }
}

}  // namespace

void game::resetNumbers() { reset<3>(); }

namespace {

// Has them closer together.
void resetNumbersBroken() { reset<2>(); }

}  // namespace

PORT(0x8012e3a8, resetNumbers, resetNumbersBroken)
