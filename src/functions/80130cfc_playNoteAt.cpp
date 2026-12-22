#include "ported.h"
#include "registry.h"

// 80130cfc  s16 playNoteAt(const Bank* bank, u8 tone, u8 program, u8 key, int voice, s16 x, s16 z, s16 volume)
//
// playNote (8012fe14h) for something in the room: the volumes of the two sides are those placeSound (80130each) works out for the place. They stay behind in the halfwords at 801bfbdch and 801bfbdeh, and only
// their low bytes go to playNote. Returns the voice.
//
// Side effects: the two halfwords, and those of the two functions.

using namespace game;

namespace {

template <bool swapped>
s16 playAt(Ptr<Bank> bank, u8 tone, u8 program, u8 key, s32 voice, s16 x, s16 z, s16 volume) {
    const Ptr<s16> left{0x801bfbdc}, right{0x801bfbde};
    placeSoundAt(x, z, volume, left, right);
    const u8 a = *left, b = *right;
    return playNote(bank, tone, program, key, swapped ? b : a, swapped ? a : b, voice);
}

}  // namespace

s16 game::playNoteAt(Ptr<Bank> bank, u8 tone, u8 program, u8 key, s32 voice, s16 x, s16 z, s16 volume) {
    return playAt<false>(bank, tone, program, key, voice, x, z, volume);
}

namespace {

// The sides the other way around.
s16 playNoteAtBroken(Ptr<Bank> bank, u8 tone, u8 program, u8 key, s32 voice, s16 x, s16 z, s16 volume) {
    return playAt<true>(bank, tone, program, key, voice, x, z, volume);
}

}  // namespace

PORT(0x80130cfc, playNoteAt, playNoteAtBroken)
