#include "ported.h"
#include "registry.h"

// 8012bb60  void readSteps(Reader* reader)
//
// Reads the steps of a sequence, the ones loadStep (8012c284h) goes through. The sequence is the one being read in, at the address in the word at 801aff58h, and the stream one next16 (8012b6e4h) reads from. The memory comes from forward1 (8016571ch), whose three further arguments are leftovers the allocation doesn't look at.
// How many there are, 16 bits, goes to +1ah of the sequence, and the address of them, 24 bytes each, to +0ch. For each the stream has eleven numbers of 16 bits. The first isn't used. The others go to +0, +2, +4, +6, +8, +0ah, +0ch, +10h, +12h and +14h, but what goes to +6, the duration, is the fourth of them less the third: so the stream has the first and the last picture there, or the first and
// the last frame. +0eh and +16h are left as they are.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 sign>
void readAll(u32 reader) {
    const auto sequence = [] { return read<u32>(0x801aff58); };
    const u16 count = next16(reader);
    write<u16>(sequence() + 0x1a, count);
    const u32 steps = forward1(s16(count) * 24, 0, 0, 0);
    write<u32>(sequence() + 12, steps);
    for (s32 i = 0; i < read<s16>(sequence() + 0x1a); i++) {
        const u32 step = read<u32>(sequence() + 12) + i * 24;
        next16(reader);
        for (u32 offset : {0, 2, 4, 6, 8, 10, 12, 16, 18, 20}) write<u16>(step + offset, next16(reader));
        write<u16>(step + 6, read<u16>(step + 6) + sign * read<u16>(step + 4));
    }
}

}  // namespace

void game::readSteps(u32 reader) { readAll<-1>(reader); }

namespace {

// Has the end for the duration.
void readStepsBroken(u32 reader) { readAll<0>(reader); }

}  // namespace

PORT(0x8012bb60, readSteps, readStepsBroken)
