#include "ported.h"
#include "registry.h"

// 8012fd38  s16 playBankNote(const Bank* bank, int number, int voice)
//
// The same as playNote (8012fe14h) for one of the notes of the bank: tone, program and key are the bytes at +0, +1 and +2 of its 6, and the one at +4 is the volume of both sides. Takes the next
// voice of the ring for a negative one, and returns the voice.
//
// Side effects: the ring, and what the library does.

using namespace game;

namespace {

template <s32 offset>
s16 play(Ptr<Bank> bank, s32 number, s32 wanted) {
    const Note note = (*bank).notes()[number + offset];
    const s16 voice = nextVoice(wanted);
    const u8 volume = scale127(note.volume(), 127);
    library::keyOnV(voice, (*bank).samples(), note.program(), note.tone(), note.key(), 0, volume, volume);
    return voice;
}

}  // namespace

s16 game::playBankNote(Ptr<Bank> bank, s32 number, s32 voice) { return play<0>(bank, number, voice); }

namespace {

// Plays the one after it.
s16 playBankNoteBroken(Ptr<Bank> bank, s32 number, s32 voice) { return play<1>(bank, number, voice); }

}  // namespace

PORT(0x8012fd38, playBankNote, playBankNoteBroken)
