#include "ported.h"
#include "registry.h"

// 8012fc18  s16 playNoteOf(Bank* banks, s16 which, u8 tone, u8 program, u8 key, u8 volume, int voice)
//
// playNote (8012fe14h) with the same volume on both sides, and with the bank taken from an array of records of 28 bytes, the one at 801bfa30h for a null pointer, like play (8012fa98h) does.
// Returns the voice.
//
// Side effects: those of playNote.

using namespace game;

namespace {

template <s32 size>
s16 playOf(Ptr<Bank> banks, s16 which, u8 tone, u8 program, u8 key, u8 volume, s32 voice) {
    const Ptr<Bank> bank{(banks ? banks.address() : 0x801bfa30) + which * size};
    return playNote(bank, tone, program, key, volume, volume, voice);
}

}  // namespace

s16 game::playNoteOf(Ptr<Bank> banks, s16 which, u8 tone, u8 program, u8 key, u8 volume, s32 voice) {
    return playOf<28>(banks, which, tone, program, key, volume, voice);
}

namespace {

// Takes records of 24 bytes.
s16 playNoteOfBroken(Ptr<Bank> banks, s16 which, u8 tone, u8 program, u8 key, u8 volume, s32 voice) {
    return playOf<24>(banks, which, tone, program, key, volume, voice);
}

}  // namespace

PORT(0x8012fc18, playNoteOf, playNoteOfBroken)
