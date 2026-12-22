#include "ported.h"
#include "registry.h"

// 80127f20  void clearBitIn(Bits* bits, s16 number, s16 group)
//
// clearBit (801280a0h) for a group that is given and not the current one: clears the bit in one of three lists of 64 bits for each group, at +698h for numbers below 64, at +6b8h below 128 and at +6d8h from there on.
//
// Side effects: those two words. Returns nothing.
//
// No session had called it when this was written. Session 159 did.

using namespace game;

namespace {

template <s32 last>
void clear(u32 bits, s16 number, s16 group) {
    const u32 place = bits + group * 8 + (number >= last ? 0x6d8 : number >= 64 ? 0x6b8 : 0x698);
    const s32 shift = number - (number >= last ? last : number >= 64 ? 64 : 0);
    const uint64_t bit = uint64_t(1) << (shift & 63);
    write<u32>(place, read<u32>(place) & ~u32(bit));
    write<u32>(place + 4, read<u32>(place + 4) & ~u32(bit >> 32));
}

}  // namespace

void game::clearBitIn(u32 bits, s16 number, s16 group) { clear<128>(bits, number, group); }

namespace {

// Has 128 in the middle list, where it is bit 0.
void clearBitInBroken(u32 bits, s16 number, s16 group) { clear<129>(bits, number, group); }

}  // namespace

PORT(0x80127f20, clearBitIn, clearBitInBroken)
