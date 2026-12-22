#include "ported.h"
#include "registry.h"

// 80130a38  s16 playActorSound1(const Actor* actor)
//
// Plays one of the four sounds an actor has in the records setRecord (80130994h) fills, 20 bytes each from 801bfc98h on. The record is that of the signed halfword at +0 of the actor; its first word is the address of a bank, and the others are the numbers of notes in it. For record 0 that is playNoteAsLoud (8012ff08h), both sides 20; for the others playBankNoteAt (80130c68h) for the place of the actor, x and z of the words at +17c8h and +17d0h in units of 4096, as 16 bits. By the next voice in both.
// It is the word at +4 of the record this time.
//
// Side effects: those of the two.
//
// No session has called it.

using namespace game;

s16 game::playActorSound(Ptr<s16> actor, u32 which) {
    const u32 record = 0x801bfc98 + *actor * 20;
    const Ptr<Bank> bank{read<u32>(record)};
    const s32 note = read<s32>(record + which * 4);
    if (*actor == 0) return playNoteAsLoud(bank, note, -1, 20, 20);
    return playBankNoteAt(bank, note, -1, read<s32>(actor.address() + 0x17c8) >> 12, read<s32>(actor.address() + 0x17d0) >> 12);
}

namespace {

s16 playActorSound1(Ptr<s16> actor) { return playActorSound(actor, 1); }
s16 playActorSound1Broken(Ptr<s16> actor) { return playActorSound(actor, 2); }

}  // namespace

PORT(0x80130a38, playActorSound1, playActorSound1Broken)
