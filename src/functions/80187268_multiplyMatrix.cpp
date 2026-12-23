#include "ported.h"
#include "registry.h"

// 80187268  void multiplyMatrix(const Matrix* matrix)
//
// Multiplies the matrix on top of the stack (801eb560h) with another one, place and all, by CompMatrixLV (80177c80h), and it takes the result.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool back>
void multiply(u32 matrix) {
    const u32 top = read<u32>(0x801eb560);
    call(0x80177c80, back ? matrix : top, back ? top : matrix, top);
}

void multiplyMatrix(u32 matrix) { multiply<false>(matrix); }

// The other way round.
void multiplyMatrixBroken(u32 matrix) { multiply<true>(matrix); }

}  // namespace

PORT(0x80187268, multiplyMatrix, multiplyMatrixBroken)
