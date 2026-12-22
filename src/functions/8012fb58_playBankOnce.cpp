#include "ported.h"
#include "registry.h"

// 8012fb58  s16 playBankOnce(Bank* banks, s16 which, s16 number, s16 voice)
//
// play (8012fa98h), but music is played once: SsSeqPlay(number, 1, 1). The rest is the same: a note of the bank when it has no music, a null list for the one at 801bfa30h, and what is returned.
//
// Side effects: those of play.
//
// No session has called it.

using namespace game;

namespace {

template <s32 loops>
s16 once(Ptr<Bank> banks, s16 which, s16 number, s16 voice) {
    const u32 record = (banks ? banks.address() : 0x801bfa30) + which * 28;
    const u32 sequence = read<u32>(record + 0x10);
    if (!sequence) return playBankNote(Ptr<Bank>(record), number, voice);
    const s16 opened = library::seqOpen(sequence, read<s16>(record + 2));
    write<u16>(record + 0x14, opened);
    library::seqPlay(opened, 1, loops);
    return opened;
}

s16 playBankOnce(Ptr<Bank> banks, s16 which, s16 number, s16 voice) { return once<1>(banks, which, number, voice); }

// Twice.
s16 playBankOnceBroken(Ptr<Bank> banks, s16 which, s16 number, s16 voice) { return once<2>(banks, which, number, voice); }

}  // namespace

PORT(0x8012fb58, playBankOnce, playBankOnceBroken)
