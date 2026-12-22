#include "ported.h"
#include "registry.h"

// 8013165c  void playHitSound(unused, const Actor* actor)
//
// When the hit an actor had is of kind 0, the byte at +1758h, plays a sound where the actor is with playNoteAt (80130cfch): from its own bank, the address at +1834h, tone 0, program 2, key 60, volume 127, the next voice.
// The place is the words at +17c8h and +17d0h without their fraction of 12 bits, as 16 bits. Kinds 1 and above have no sound; the code tells 1 from the others, with the same result.
//
// Side effects: those of playNoteAt. Returns nothing.

using namespace game;

namespace {

template <s32 program>
void playHit(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    if (read<u8>(actor.base + 0x1758)) return;
    playNoteAt(Ptr<Bank>(read<u32>(actor.base + 0x1834)), 0, program, 60, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, 127);
}

}  // namespace

void game::playHitSound(u32, Ptr<Actor> actor) { playHit<2>(actor); }

namespace {

// Another program.
void playHitSoundBroken(u32, Ptr<Actor> actor) { playHit<1>(actor); }

}  // namespace

PORT(0x8013165c, playHitSound, playHitSoundBroken)
