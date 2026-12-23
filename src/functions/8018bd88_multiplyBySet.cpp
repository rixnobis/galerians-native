#include "mesh.h"
#include "registry.h"

// 8018bd88  Matrix* multiplyBySet(const Matrix* matrix, Matrix* out)
//
// Multiplies the rotation that is set in the GTE with the nine numbers of a matrix, column by column as vector 0 (MVMVA 486012h, without translation), and writes the nine numbers of the result. The last one is written as a word, with its sign in the gap behind it. The two matrices can be the same. Returns the second.
//
// Side effects: those, and what is left in the GTE.

using namespace game;

namespace {

template <bool whole>
u32 multiply(u32 matrix, u32 out) {
    u32 results[3][3];
    for (u32 column = 0; column < 3; column++) {
        const u32 at = matrix + column * 2;
        gte::setData(0, read<u16>(at) | read<u16>(at + 6) << 16);
        gte::setData(1, read<u16>(at + 12));
        gte::command(0x486012);
        for (u32 row = 0; row < 3; row++) results[row][column] = gte::data(9 + row);
    }
    for (u32 i = 0; i < 8; i++) write<u16>(out + i * 2, results[i / 3][i % 3]);
    if (whole) {
        write<u32>(out + 16, results[2][2]);
    } else {
        write<u16>(out + 16, results[2][2]);
    }
    return out;
}

u32 multiplyBySet(u32 matrix, u32 out) { return multiply<true>(matrix, out); }

// Leaves the gap alone.
u32 multiplyBySetBroken(u32 matrix, u32 out) { return multiply<false>(matrix, out); }

}  // namespace

PORT(0x8018bd88, multiplyBySet, multiplyBySetBroken)
