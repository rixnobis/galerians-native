#include "ported.h"
#include "registry.h"

// 80120524  void playThreeSounds()
//
// A task that plays three sounds of the player's, one after another, and is over after 55 frames (nextFrame, 8018539ch). A sound is three bytes, for playNote (8012fe14h) with the bank whose address is in the word at 801bfa2ch and any voice:
//   after the 11th frame   the one at the address in the word at +1850h of the player, with volume 127
//   after the 31st         the one by the word at +184ch, with 100
//   after the 51st         the first one again, with 80
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 first>
void play() {
    const auto sound = [](u32 which, u8 volume) {
        const Ptr<u8> note{read<u32>(c_actors.address() + which)};
        playNote(Ptr<Bank>(read<u32>(0x801bfa2c)), note[0], note[1], note[2], volume, volume, -1);
    };
    for (s32 i = 0; i < 55; i++) {
        library::nextFrame();
        if (i == first) sound(0x1850, 127);
        if (i == 30) sound(0x184c, 100);
        if (i == 50) sound(0x1850, 80);
    }
}

void playThreeSounds() { play<10>(); }

// Is early with the first one.
void playThreeSoundsBroken() { play<9>(); }

}  // namespace

PORT(0x80120524, playThreeSounds, playThreeSoundsBroken)
