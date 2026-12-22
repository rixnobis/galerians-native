#include "ported.h"
#include "registry.h"

// 8013082c  int playVoice0(unused, s16 note)
//
// Plays one of the notes of the bank at the address in the word at 801bfa08h on voice 0, like playBankNote (8012fd38h) does, and sets its pitch bend to zero with the library's SsUtPitchBend.
// bendVoice0 (801308e8h) then changes that one. Always returns 0.
//
// Side effects: what the library does.

using namespace game;

namespace {

template <s16 amount>
s32 play(s16 number) {
    const Bank bank{{read<u32>(0x801bfa08)}};
    const Note note = bank.notes()[number];
    const u8 volume = scale127(note.volume(), 127);
    library::keyOnV(0, bank.samples(), note.program(), note.tone(), note.key(), 0, volume, volume);
    library::pitchBend(0, bank.samples(), note.program(), note.key(), amount);
    return 0;
}

}  // namespace

s32 game::playVoice0(u32, s16 note) { return play<0>(note); }

namespace {

// Starts it bent.
s32 playVoice0Broken(u32, s16 note) { return play<64>(note); }

}  // namespace

PORT(0x8013082c, playVoice0, playVoice0Broken)
