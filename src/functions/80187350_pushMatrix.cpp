#include "ported.h"
#include "registry.h"

// 80187350  void pushMatrix()
//
// Keeps the matrix on top, at the address in the word at 801eb560h, which stays as it is. The others are behind the address in the word at 801eb544h, from +4 on, 32 bytes each, and the halfword at +2 there says how many. It goes behind those, and there is one more.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 words>
void push() {
    const u32 top = read<u32>(0x801eb560), stack = read<u32>(0x801eb544);
    const u32 to = stack + 4 + read<s16>(stack + 2) * 32;
    for (s32 i = 0; i < words; i++) write<u32>(to + i * 4, read<u32>(top + i * 4));
    write<u16>(stack + 2, read<u16>(stack + 2) + 1);
}

void pushMatrix() { push<8>(); }

// Without the last number.
void pushMatrixBroken() { push<7>(); }

}  // namespace

PORT(0x80187350, pushMatrix, pushMatrixBroken)
