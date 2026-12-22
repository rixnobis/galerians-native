#include "ported.h"
#include "registry.h"

// 80146d88  void wayTo(const s32* from, const s32* to, s32* square, u16* angle)
//
// How far and which way it is from one place to another on the floor, x and z being the first and the third of three words: the sum of the squares of the differences goes to the third argument, without the root, and with 32 bits, and the direction, ratan2(x, z) as 12 bits, to the last.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 mask>
void way(Ptr<s32> from, Ptr<s32> to, Ptr<s32> square, Ptr<u16> angle) {
    const s32 dx = to[0] - from[0], dz = to[2] - from[2];
    *square = dx * dx + dz * dz;
    *angle = library::ratan2(dx, dz) & mask;
}

void wayTo(Ptr<s32> from, Ptr<s32> to, Ptr<s32> square, Ptr<u16> angle) { way<0xfff>(from, to, square, angle); }

// Leaves the sign.
void wayToBroken(Ptr<s32> from, Ptr<s32> to, Ptr<s32> square, Ptr<u16> angle) { way<0xffff>(from, to, square, angle); }

}  // namespace

PORT(0x80146d88, wayTo, wayToBroken)
