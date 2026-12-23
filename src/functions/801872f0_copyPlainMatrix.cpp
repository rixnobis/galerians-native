#include "ported.h"
#include "registry.h"

// 801872f0  void copyPlainMatrix(Matrix* out)
//
// Copies the matrix at the address in the word at 801eb558h, 8 words, the one that changes nothing.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <s32 words>
void copyFrom(u32 from, Ptr<u32> out) {
    for (s32 i = 0; i < words; i++) out[i] = read<u32>(from + i * 4);
}

void copyPlainMatrix(Ptr<u32> out) { copyFrom<8>(read<u32>(0x801eb558), out); }

// Without the last number.
void copyPlainMatrixBroken(Ptr<u32> out) { copyFrom<7>(read<u32>(0x801eb558), out); }

}  // namespace

PORT(0x801872f0, copyPlainMatrix, copyPlainMatrixBroken)
