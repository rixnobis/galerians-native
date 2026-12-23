#include "ported.h"
#include "registry.h"

// 8018be78  Matrix* scaleColumns(Matrix* matrix, const s32* by)
//
// Multiplies the three columns of a matrix, its nine signed halfwords, with three numbers in 4096ths, the first column with the first and so on. Of a product only 32 bits are kept, and it is shifted right by 12 with its sign. The last number is written as a word, so that its sign goes into the gap behind it. Returns the matrix.
//
// Side effects: those.

using namespace game;

namespace {

template <bool last>
u32 scale(u32 matrix, Ptr<u32> by) {
    const u32 factors[] = {by[0], by[1], by[2]};
    for (u32 i = 0; i < 9; i++) {
        const u32 at = matrix + i * 2;
        const s32 product = s32(u32(s32(read<s16>(at))) * factors[i % 3]) >> 12;
        if (i == 8 && last) {
            write<u32>(at, product);
        } else {
            write<u16>(at, product);
        }
    }
    return matrix;
}

u32 scaleColumns(u32 matrix, Ptr<u32> by) { return scale<true>(matrix, by); }

// Leaves the gap alone.
u32 scaleColumnsBroken(u32 matrix, Ptr<u32> by) { return scale<false>(matrix, by); }

}  // namespace

PORT(0x8018be78, scaleColumns, scaleColumnsBroken)
