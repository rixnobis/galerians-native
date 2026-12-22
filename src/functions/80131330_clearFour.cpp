#include "ported.h"
#include "registry.h"

// 80131330  void clearFour()
//
// Sets the four halfwords at 801bfce8h to -1. Four is the number of actors, and the one caller sets them up, so it is one for each I think.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void clear() {
    for (s32 i = 0; i < count; i++) write<u16>(0x801bfce8 + i * 2, 0xffff);
}

}  // namespace

void game::clearFour() { clear<4>(); }

namespace {

// Misses the last one.
void clearFourBroken() { clear<3>(); }

}  // namespace

PORT(0x80131330, clearFour, clearFourBroken)
