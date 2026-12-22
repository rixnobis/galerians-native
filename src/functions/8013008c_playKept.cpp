#include "ported.h"
#include "registry.h"

// 8013008c  s16 playKept(Bank* banks, s16 which, s16 number, s16 volume, s16 rises, s16 falls, s16 a, s16 b)
//
// Plays a sound with play (8012fa98h) and keeps track of it, so that its volume can change with time and stopAll (80130764h) can end it. It takes the next record of 24 bytes at 801bfbe8h; the halfword at 801bfc90h is how many there are. With 15 or more it returns
// -1 and does nothing, though clearSounds (8013003ch) empties only seven and the count itself comes right after them. The voice is 8 plus the number of the record. The record gets
//   +0  banks, a word     +4  which     +6  number     +8  the voice     +0ah  rises     +14h  the volume
//   +0ch  1 when it rises, or else falls     +0eh and +10h  a and b, only when it rises
//   +12h  the volume, or 0 when falls isn't zero and the bank has a sequence     +16h  the number of the sequence, for a bank that has one
// With rises not zero the sound starts from volume 0, else with the volume given, set for the sequence by SsSeqSetVol or for the voice by SsUtSetVVol, both sides alike.
// Then the library's 80184d00h gets the function 801305d8h of the game, that has to be the one that changes the volume, with the number of the record. Its fourth argument isn't given, so it is what the function that set
// the volume left in $a3.
// Returns the number of the record.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 firstVoice>
s16 playIt(u32 banks, s16 which, s16 number, s16 volume, s16 rises, s16 falls, s16 a, s16 b) {
    const Ref<s16> count{0x801bfc90};
    const s16 mine = count;
    if (mine >= 15) return -1;
    const u32 record = 0x801bfbe8 + mine * 24, bank = banks + which * 28;
    const s16 voice = mine + firstVoice;
    write<u16>(record + 8, voice);
    write<u32>(record, banks);
    write<u16>(record + 4, which);
    write<u16>(record + 6, number);
    write<u16>(record + 0xa, rises);
    if (rises) {
        write<u16>(record + 0xe, a);
        write<u16>(record + 0x10, b);
    }
    write<u16>(record + 0x14, volume);
    write<u16>(record + 0xc, rises ? 1 : falls);
    const s16 playing = playBank(Ptr<Bank>(banks), which, number, voice);
    const auto again = [&] { return 0x801bfbe8 + count * 24; };
    write<u16>(again() + 0x12, falls && read<u32>(bank + 0x10) ? 0 : volume);
    const s16 now = rises ? 0 : volume;
    if (read<u32>(bank + 0x10)) {
        write<u16>(again() + 0x16, playing);
        library::seqSetVolume(read<s16>(bank + 0x14), now, now);
    } else {
        library::voiceSetVolume(voice, now, now);
    }
    library::callInTask(0x801305d8, 0, count, leftoverA3());
    write<u16>(count.address(), count + 1);
    return mine;
}

s16 playKept(u32 banks, s16 which, s16 number, s16 volume, s16 rises, s16 falls, s16 a, s16 b) {
    return playIt<8>(banks, which, number, volume, rises, falls, a, b);
}

// Uses the voice before.
s16 playKeptBroken(u32 banks, s16 which, s16 number, s16 volume, s16 rises, s16 falls, s16 a, s16 b) {
    return playIt<7>(banks, which, number, volume, rises, falls, a, b);
}

}  // namespace

PORT(0x8013008c, playKept, playKeptBroken)
