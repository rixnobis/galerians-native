#include "ported.h"
#include "registry.h"

// 801873b8  void popMatrix()
//
// The opposite of pushMatrix (80187350h): the last matrix that was kept goes on top again, and there is one less. It doesn't look whether there is any.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 words>
void pop() {
    const u32 stack = read<u32>(0x801eb544), top = read<u32>(0x801eb560);
    const u32 from = stack + read<s16>(stack + 2) * 32 - 28;
    for (s32 i = 0; i < words; i++) write<u32>(top + i * 4, read<u32>(from + i * 4));
    write<u16>(stack + 2, read<u16>(stack + 2) - 1);
}

void popMatrix() { pop<8>(); }

// Without the last number.
void popMatrixBroken() { pop<7>(); }

}  // namespace

PORT(0x801873b8, popMatrix, popMatrixBroken)
