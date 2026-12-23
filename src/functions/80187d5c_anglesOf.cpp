#include "ported.h"
#include "registry.h"

// 80187d5c  void anglesOf(s16* out, const Matrix* matrix)
//
// The three angles of a matrix, whose nine numbers are signed halfwords, row by row. The second angle is arcSine (8018df38h) of the last number of the first row. When the first two of that row are both 0, a look straight up or down, the first angle is 0 if the middle number of all is above 0, and otherwise 2048, half a turn, and the third is 0.
// Otherwise the first is the library's ratan2 (80178820h) of the last number of the second row, negated, and the last of the third, and the third angle ratan2 of the second number of the first row, negated, and the first.
//
// Side effects: the three halfwords at out. Returns nothing.

using namespace game;

namespace {

template <s16 half>
void find(Ptr<s16> out, Ptr<s16> matrix) {
    out[1] = call<s32>(0x8018df38, s16(matrix[2]));
    if (!read<u32>(matrix.address())) {
        out[0] = matrix[4] > 0 ? 0 : half;
        out[2] = 0;
        return;
    }
    out[0] = call<s32>(0x80178820, -matrix[5], s16(matrix[8]));
    out[2] = call<s32>(0x80178820, -matrix[1], s16(matrix[0]));
}

void anglesOf(Ptr<s16> out, Ptr<s16> matrix) { find<2048>(out, matrix); }
void anglesOfBroken(Ptr<s16> out, Ptr<s16> matrix) { find<1024>(out, matrix); }

}  // namespace

PORT(0x80187d5c, anglesOf, anglesOfBroken)
