#include "ported.h"
#include "registry.h"

// 8018746c  void matrixOfSizes(const s16* sizes, Matrix* out)
//
// A matrix that only makes things larger or smaller: the one that changes nothing (801872f0h), with three halfwords for the three 4096s in it.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 numbers>
void make(Ptr<s16> sizes, Ptr<s16> out) {
    call(0x801872f0, out);
    for (u32 i = 0; i < numbers; i++) out[i * 4] = s16(sizes[i]);
}

void matrixOfSizes(Ptr<s16> sizes, Ptr<s16> out) { make<3>(sizes, out); }

// Leaves the third.
void matrixOfSizesBroken(Ptr<s16> sizes, Ptr<s16> out) { make<2>(sizes, out); }

}  // namespace

PORT(0x8018746c, matrixOfSizes, matrixOfSizesBroken)
