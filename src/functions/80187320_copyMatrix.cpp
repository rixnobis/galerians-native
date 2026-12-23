#include "ported.h"
#include "registry.h"

// 80187320  void copyMatrix(Matrix* out)
//
// Copies the matrix on top of the stack of them, 8 words, whose address is in the word at 801eb560h.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <s32 words>
void copyFrom(u32 from, Ptr<u32> out) {
    for (s32 i = 0; i < words; i++) out[i] = read<u32>(from + i * 4);
}

void copyMatrix(Ptr<u32> out) { copyFrom<8>(read<u32>(0x801eb560), out); }

// Without the last number.
void copyMatrixBroken(Ptr<u32> out) { copyFrom<7>(read<u32>(0x801eb560), out); }

}  // namespace

PORT(0x80187320, copyMatrix, copyMatrixBroken)
