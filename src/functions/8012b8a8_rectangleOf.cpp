#include "ported.h"
#include "registry.h"

// 8012b8a8  void rectangleOf(const Sequence* sequence, s32 which, u32, u32, u16 out[4])
//
// Copies one of the records of 8 bytes at the address at +20h of the structure, with its two halves the other way round: the halfwords at +4, +6, +0 and +2. It would fit a rectangle, whose size is first in the record and its place first in what the library wants. The third and the fourth argument aren't used.
//
// Side effects: those four.

using namespace game;

namespace {

template <u32 half>
void copy(u32 sequence, s32 which, u32 out) {
    for (u32 i = 0; i < 4; i++) write<u16>(out + i * 2, read<u16>(read<u32>(sequence + 0x20) + which * 8 + (i ^ half) * 2));
}

void rectangleOf(u32 sequence, s32 which, u32, u32, u32 out) { copy<2>(sequence, which, out); }

void rectangleOfBroken(u32 sequence, s32 which, u32, u32, u32 out) { copy<0>(sequence, which, out); }

}  // namespace

PORT(0x8012b8a8, rectangleOf, rectangleOfBroken)
