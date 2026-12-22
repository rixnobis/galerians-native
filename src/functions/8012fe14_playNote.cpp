#include "ported.h"
#include "registry.h"

// 8012fe14  s16 playNote(const Bank* bank, u8 tone, u8 program, u8 key, u8 left, u8 right, int voice)
//
// Starts a sound with the library's SsUtKeyOnV: the samples are those of the signed halfword at +2 of the bank, the fine tuning is 0, and the two volumes go through scale127 (8012fff0h)
// with 127, which leaves them as they are. The voice is the one given, or for a negative one the next of a ring.
// The ring is the halfword at 801bf7e8h: its value is the voice and it goes up by one, from 23 back to 15, so voices from there up are used in turn and the ones under 15 only
// when asked for.
// Returns the voice, as 16 bits. What SsUtKeyOnV returns is dropped.
//
// Side effects: the ring, and what the library does.

using namespace game;

s16 game::nextVoice(s32 wanted) {
    if (wanted >= 0) return wanted;
    const Ptr<s16> ring{0x801bf7e8};
    const s16 voice = *ring;
    *ring = voice + 1;
    if (*ring >= 24) *ring = 15;
    return voice;
}

namespace {

s16 play(Ptr<Bank> bank, u8 tone, u8 program, u8 key, u8 left, u8 right, s16 voice) {
    library::keyOnV(voice, (*bank).samples(), program, tone, key, 0, scale127(left, 127), scale127(right, 127));
    return voice;
}

}  // namespace

s16 game::playNote(Ptr<Bank> bank, u8 tone, u8 program, u8 key, u8 left, u8 right, s32 voice) {
    return play(bank, tone, program, key, left, right, nextVoice(voice));
}

namespace {

// Takes voice 0 for no voice.
s16 playNoteBroken(Ptr<Bank> bank, u8 tone, u8 program, u8 key, u8 left, u8 right, s32 voice) {
    return play(bank, tone, program, key, left, right, nextVoice(voice ? voice : -1));
}

}  // namespace

PORT(0x8012fe14, playNote, playNoteBroken)
