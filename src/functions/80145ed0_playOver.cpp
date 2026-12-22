#include "ported.h"
#include "registry.h"

// 80145ed0  void playOver(Actor* actor, s16 number)
//
// playOut (80145cf4h) with bit 13 of the actor's flags set, so that the animation starts again whenever it ends. Afterwards the bit is as it was before.
// What it returns is what its caller had in $s2, so nothing.
//
// Side effects: those of playOut.

using namespace game;

namespace {

template <u32 bit>
void play(u32 base, s16 number) {
    const Ref<u32> flags = Actor{base}.flags();
    const u32 before = flags & bit;
    write<u32>(flags.address(), flags | bit);
    playOut(base, number);
    write<u32>(flags.address(), (flags & ~bit) | before);
}

void playOver(u32 actor, s16 number) { play<0x2000>(actor, number); }

// Takes another bit.
void playOverBroken(u32 actor, s16 number) { play<0x4000>(actor, number); }

}  // namespace

PORT(0x80145ed0, playOver, playOverBroken)
