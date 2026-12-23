#include "ported.h"
#include "registry.h"

// 80187294  void loadMatrix(const Matrix* matrix)
//
// Puts a matrix, 32 bytes, in place of the one on top of the stack, whose address is in the word at 801eb560h. 0 stands for the matrix that changes nothing (801872f0h).
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <u32 words>
void load(Ptr<u32> matrix) {
    const Ptr<u32> top{read<u32>(0x801eb560)};
    if (!matrix) {
        call(0x801872f0, top);
        return;
    }
    for (u32 i = 0; i < words; i++) top[i] = matrix[i];
}

void loadMatrix(Ptr<u32> matrix) { load<8>(matrix); }

// Leaves the old place.
void loadMatrixBroken(Ptr<u32> matrix) { load<5>(matrix); }

}  // namespace

PORT(0x80187294, loadMatrix, loadMatrixBroken)
