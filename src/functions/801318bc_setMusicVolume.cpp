#include "ported.h"
#include "registry.h"

// 801318bc  s16 setMusicVolume(const Bank* banks, s16 which, s16 volume)
//
// Gives both sides of the music of a bank, by the number startMusic (8013183ch) has left at +14h of it, the volume (SsSeqSetVol). Returns that number.
//
// Side effects: the library's.
//
// No session has called it.

using namespace game;

namespace {

template <s16 less>
s16 setVolume(u32 banks, s16 which, s16 volume) {
    const Ref<s16> number{banks + which * 28 + 20};
    library::seqSetVolume(number, volume, volume - less);
    return number;
}

s16 setMusicVolume(u32 banks, s16 which, s16 volume) { return setVolume<0>(banks, which, volume); }

// The right side is quieter.
s16 setMusicVolumeBroken(u32 banks, s16 which, s16 volume) { return setVolume<1>(banks, which, volume); }

}  // namespace

PORT(0x801318bc, setMusicVolume, setMusicVolumeBroken)
