#include "ported.h"
#include "registry.h"

// 8012fca4  void stopSound(const Sound* sounds, s16 number, s16 voice)
//
// Stops a sound out of a table of 28-byte records, the one at 801bfa30h when the first argument is zero. When the word at +10h of the record is zero it is a sound on a voice, and
// that voice is stopped with the library's SsUtKeyOffV. Otherwise it is a sequence, whose number is the signed halfword at +14h, and it is stopped with SsSeqStop and closed with SsSeqClose.
//
// Side effects: what the library does. Returns nothing.

using namespace game;

namespace {

template <bool closes>
void stop(u32 sounds, s16 number, s16 voice) {
    const u32 record = (sounds ? sounds : 0x801bfa30) + number * 28;
    if (read<u32>(record + 0x10) == 0) {
        library::keyOffV(voice);
        return;
    }
    call(0x8016c210, s16(read<s16>(record + 0x14)));
    if (closes) call(0x801682ac, s16(read<s16>(record + 0x14)));
}

}  // namespace

void game::stopSound(u32 sounds, s16 number, s16 voice) { stop<true>(sounds, number, voice); }

namespace {

// Doesn't close the sequence.
void stopSoundBroken(u32 sounds, s16 number, s16 voice) { stop<false>(sounds, number, voice); }

}  // namespace

PORT(0x8012fca4, stopSound, stopSoundBroken)
