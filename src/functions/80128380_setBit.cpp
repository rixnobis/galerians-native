#include "ported.h"
#include "registry.h"

// 80128380  void setBit(Bits* bits, s16 number)
//
// Sets the bit testBit (80128600h) reads, in the group that is current, the word at +0. A group has three sets of 64 bits: numbers under 64 are at +698h + 8 * group, those from 64 to 127
// at +6b8h + 8 * group, those from 128 at +6d8h + 8 * group. The number less 0, 64 or 128 is the shift, modulo 64. It is done on a 64 bit integer, so both words are written back.
//
// Side effects: those two words. I take it to return nothing: $v0 has the low word, but nobody I can see calls it.

using namespace game;

namespace {

template <s32 last>
void set(Ptr<Bits> bits, s16 number) {
    const u32 group = bits.address() + (*bits).current() * 8;
    const u32 place = group + (number >= last ? 0x6d8 : number >= 64 ? 0x6b8 : 0x698);
    const s32 shift = number - (number >= last ? last : number >= 64 ? 64 : 0);
    const uint64_t bit = uint64_t(1) << (shift & 63);
    write<u32>(place, read<u32>(place) | u32(bit));
    write<u32>(place + 4, read<u32>(place + 4) | u32(bit >> 32));
}

void setBit(Ptr<Bits> bits, s16 number) { set<128>(bits, number); }

// Has 128 in the middle set, where it is bit 0.
void setBitBroken(Ptr<Bits> bits, s16 number) { set<129>(bits, number); }

}  // namespace

PORT(0x80128380, setBit, setBitBroken)
