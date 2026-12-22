#include "ported.h"
#include "registry.h"

// 801494d0  void clearProgress()
//
// For each of the four actors zeroes a halfword in the array at 801cad58h and the one at +1782h of the actor. The functions around it in memory are about how far an attack is.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void clear() {
    for (s32 i = 0; i < count; i++) {
        write<u16>(0x801cad58 + i * 2, 0);
        write<u16>((c_actors + i).address() + 0x1782, 0);
    }
}

}  // namespace

void game::clearProgress() { clear<4>(); }

namespace {

// Misses the last one.
void clearProgressBroken() { clear<3>(); }

}  // namespace

PORT(0x801494d0, clearProgress, clearProgressBroken)
