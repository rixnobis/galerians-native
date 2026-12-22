#include "ported.h"
#include "registry.h"

// 80145240  int distance(const int* a, const int* b, int* out)
//
// The distance on the floor between two points of three words, x and z being the first and the third: the square root, by the library's SquareRoot0, of the sum of the squares of the
// differences, wrapping at 32 bits. Stored to out, and returned.
// The differences, a less b, are also left in the first and the third word of a buffer whose address is the word at 801eb548h.
//
// Side effects: those three words.

using namespace game;

namespace {

template <bool keepsZ>
s32 measure(Ptr<s32> a, Ptr<s32> b, Ptr<s32> out) {
    const Ptr<s32> buffer{read<u32>(0x801eb548)};
    const s32 dx = a[0] - b[0];
    buffer[0] = dx;
    const s32 dz = a[2] - b[2];
    if (keepsZ) buffer[2] = dz;
    const s32 result = library::squareRoot0(dx * dx + dz * dz);
    *out = result;
    return result;
}

}  // namespace

s32 game::distance(Ptr<s32> a, Ptr<s32> b, Ptr<s32> out) { return measure<true>(a, b, out); }

namespace {

// Only leaves the first difference behind.
s32 distanceBroken(Ptr<s32> a, Ptr<s32> b, Ptr<s32> out) { return measure<false>(a, b, out); }

}  // namespace

PORT(0x80145240, distance, distanceBroken)
