#include "ported.h"
#include "registry.h"

// 80128220  void setBitOf(Bits* bits, s16 number, s16 copy)
//
// setBit (80128380h) with the copy given by the caller instead of read from the structure.
//
// Side effects: the two words of that set and copy, both of which are written back. Returns nothing.

using namespace game;

namespace {

template <s32 last>
void set(u32 bits, s16 number, s16 copy) {
    const s32 group = number >= last ? 2 : number >= 64 ? 1 : 0;
    const u32 word = bits + 0x698 + group * 0x20 + copy * 8 + ((number & 63) >= 32 ? 4 : 0);
    write<u32>(word, read<u32>(word) | 1u << (number & 31));
}

}  // namespace

void game::setBitOf(u32 bits, s16 number, s16 copy) { set<128>(bits, number, copy); }

namespace {

// Has 128 in the middle set, where it is bit 0.
void setBitOfBroken(u32 bits, s16 number, s16 copy) { set<129>(bits, number, copy); }

}  // namespace

PORT(0x80128220, setBitOf, setBitOfBroken)
