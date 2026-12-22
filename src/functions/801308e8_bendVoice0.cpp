#include "ported.h"
#include "registry.h"

// 801308e8  int bendVoice0(unused, s16 note, s16 amount)
//
// Bends the pitch of voice 0 with the library's SsUtPitchBend, for one of the notes of the bank at the address in the word at 801bfa08h: the samples of the bank, the program and the key of the
// note, and a bend of amount * 127 / 600, rounded toward zero. So amounts go from 0 to 600.
// Always returns 0.
//
// Side effects: what the library does.

using namespace game;

namespace {

template <s32 range>
s32 bend(s16 number, s16 amount) {
    const Bank bank{{read<u32>(0x801bfa08)}};
    const Note note = bank.notes()[number];
    library::pitchBend(0, bank.samples(), note.program(), note.key(), amount * 127 / range);
    return 0;
}

}  // namespace

s32 game::bendVoice0(u32, s16 note, s16 amount) { return bend<600>(note, amount); }

namespace {

// Has another range.
s32 bendVoice0Broken(u32, s16 note, s16 amount) { return bend<300>(note, amount); }

}  // namespace

PORT(0x801308e8, bendVoice0, bendVoice0Broken)
