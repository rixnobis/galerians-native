#include "ported.h"
#include "registry.h"

// 8013183c  s16 startMusic(Bank* banks, s16 which, s16 volume)
//
// Starts the music of a bank, 28 bytes each: opens the sequence whose address is in the word at +10h with the samples of the halfword at +2 (SsSeqOpen), keeps its number in the halfword at +14h, plays it without end (SsSeqPlay(number, 1, 0)), and gives both sides the volume (SsSeqSetVol). Returns the number. Whether there is any music isn't looked at.
//
// Side effects: that halfword, and the library's.
//
// No session has called it.

using namespace game;

namespace {

template <s32 mode>
s16 begin(u32 banks, s16 which, s16 volume) {
    const u32 bank = banks + which * 28;
    const Ref<s16> number{bank + 20};
    write<u16>(number.address(), library::seqOpen(read<u32>(bank + 16), read<s16>(bank + 2)));
    library::seqPlay(number, mode, 0);
    library::seqSetVolume(number, volume, volume);
    return number;
}

s16 startMusic(u32 banks, s16 which, s16 volume) { return begin<1>(banks, which, volume); }

// Opens it and holds it.
s16 startMusicBroken(u32 banks, s16 which, s16 volume) { return begin<0>(banks, which, volume); }

}  // namespace

PORT(0x8013183c, startMusic, startMusicBroken)
