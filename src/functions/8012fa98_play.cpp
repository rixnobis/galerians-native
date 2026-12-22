#include "ported.h"
#include "registry.h"

// 8012fa98  s16 play(Bank* banks, s16 which, s16 number, s16 voice)
//
// Plays from one of an array of records of 28 bytes, the ones playNote and playBankNote know the first 8 of. A null array stands for the one at 801bfa30h.
// When the word at +10h of the record is zero, it is a bank of notes, and this is playBankNote (8012fd38h) with the number and the voice. Otherwise that word is the address of a sequence, a
// piece of music: opens it with the library's SsSeqOpen, with the samples of the signed halfword at +2, keeps the number that gives in the halfword at +14h, and starts it with SsSeqPlay(number, 1, 0):
// at once, and 0 for how many times, which by Sony's documentation is without end. The number and the voice aren't used then.
// Returns the voice or the number of the sequence, as 16 bits.
//
// Side effects: that halfword, and what the others do.

using namespace game;

namespace {

template <s32 mode>
s16 playFrom(Ptr<Bank> banks, s16 which, s16 number, s16 voice) {
    const u32 record = (banks ? banks.address() : 0x801bfa30) + which * 28;
    const u32 sequence = read<u32>(record + 0x10);
    if (!sequence) return playBankNote(Ptr<Bank>(record), number, voice);
    const s16 opened = library::seqOpen(sequence, read<s16>(record + 2));
    write<u16>(record + 0x14, opened);
    library::seqPlay(opened, mode, 0);
    return opened;
}

}  // namespace

s16 game::playBank(Ptr<Bank> banks, s16 which, s16 number, s16 voice) { return playFrom<1>(banks, which, number, voice); }

namespace {

// Opens the music and holds it.
s16 playBroken(Ptr<Bank> banks, s16 which, s16 number, s16 voice) { return playFrom<0>(banks, which, number, voice); }

}  // namespace

PORT(0x8012fa98, playBank, playBroken)
