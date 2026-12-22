#include "ported.h"
#include "registry.h"

// 8012ff08  s16 playNoteAsLoud(const Bank* bank, s32 number, s32 voice, u8 left, u8 right)
//
// playNote (8012fe14h) for one of the notes of a bank, 6 bytes each from the address at +4 of it: tone, program and key are its first three bytes, and the two volumes are given, not taken from it. Returns the voice.
//
// Side effects: those of playNote.

using namespace game;

namespace {

}  // namespace

s16 game::playNoteAsLoud(Ptr<Bank> bank, s32 number, s32 voice, u8 left, u8 right) {
    const Note note = (*bank).notes()[number];
    return playNote(bank, note.tone(), note.program(), note.key(), left, right, voice);
}

namespace {

// The sides the other way around.
s16 playNoteAsLoudBroken(Ptr<Bank> bank, s32 number, s32 voice, u8 left, u8 right) { return playNoteAsLoud(bank, number, voice, right, left); }

}  // namespace

PORT(0x8012ff08, playNoteAsLoud, playNoteAsLoudBroken)
