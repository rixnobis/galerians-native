#include "ported.h"
#include "registry.h"

// 80130c68  s16 playBankNoteAt(const Bank* bank, s32 number, s32 voice, s16 x, s16 z)
//
// playNoteAsLoud (8012ff08h) for something in the room: the volumes of the two sides are those placeSound (80130each) works out for the place with 127. They stay behind in the halfwords at 801bfbd8h and 801bfbdah, and only their low bytes are used. Returns the voice.
//
// Side effects: the two halfwords, and those of the two functions.

using namespace game;

namespace {

template <s16 volume>
s16 playAt(Ptr<Bank> bank, s32 number, s32 voice, s16 x, s16 z) {
    const Ptr<s16> left{0x801bfbd8}, right{0x801bfbda};
    placeSoundAt(x, z, volume, left, right);
    return playNoteAsLoud(bank, number, voice, *left, *right);
}

}  // namespace

s16 game::playBankNoteAt(Ptr<Bank> bank, s32 number, s32 voice, s16 x, s16 z) { return playAt<127>(bank, number, voice, x, z); }

namespace {

// Not as loud.
s16 playBankNoteAtBroken(Ptr<Bank> bank, s32 number, s32 voice, s16 x, s16 z) { return playAt<100>(bank, number, voice, x, z); }

}  // namespace

PORT(0x80130c68, playBankNoteAt, playBankNoteAtBroken)
