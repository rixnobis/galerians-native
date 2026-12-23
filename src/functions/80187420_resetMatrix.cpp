#include "ported.h"
#include "registry.h"

// 80187420  void resetMatrix(Matrix* matrix)
//
// Makes a matrix the one that changes nothing: all 8 words 0, and then 4096 in the three numbers of the diagonal, the halfwords at 0, 8 and 16.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <u16 one>
void reset(u32 matrix) {
    for (u32 i = 0; i < 32; i += 4) write<u32>(matrix + i, 0);
    for (const u32 at : {16, 8, 0}) write<u16>(matrix + at, one);
}

void resetMatrix(u32 matrix) { reset<4096>(matrix); }
void resetMatrixBroken(u32 matrix) { reset<4095>(matrix); }

}  // namespace

PORT(0x80187420, resetMatrix, resetMatrixBroken)
