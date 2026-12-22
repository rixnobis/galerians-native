#include "ported.h"
#include "registry.h"

// 80127ef0  void clearBitsOf(Bits* bits, s32 group)
//
// Clears all bits of one of the groups that clearBit (801280a0h) and the others work on, 64 in each of the three lists, at +698h, +6b8h and +6d8h.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 lists>
void clear(u32 bits, s32 group) {
    for (u32 list = 0; list < lists; list++) {
        for (u32 k = 0; k < 8; k += 4) write<u32>(bits + 0x698 + list * 32 + group * 8 + k, 0);
    }
}

void clearBitsOf(u32 bits, s32 group) { clear<3>(bits, group); }

// Leaves out a list.
void clearBitsOfBroken(u32 bits, s32 group) { clear<2>(bits, group); }

}  // namespace

PORT(0x80127ef0, clearBitsOf, clearBitsOfBroken)
