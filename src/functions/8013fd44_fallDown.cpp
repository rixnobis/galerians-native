#include "ported.h"
#include "registry.h"

// 8013fd44  void fallDown(Actor* actor, unused, unused, u32 leftover)
//
// A turn of an actor that falls and is hit no more meanwhile. In a frame of the animation with bit 2 in its flags, the halfword at +62h of what the word at +7ch points at, and without bit 17 of the actor's own, it hits the floor: showWave (8014c038h) starts at part 1, by startCounted, with 1 for its size, playNoteAt (80130cfch) plays tone 0 of program 6, key 60, from the bank at +1834h, at the actor's place with 127, and startEffect (80124624h) gets a 3.
// When the animation has ended, by bit 1 of the flags, an actor whose health, at +1824h, is above 0 lies there: state 20, for 60 turns with number 0 and else 90, the halfword at +175ch, and animation 29 (setAnimation, 8012d2b4h). Without health it dies (80143e74h).
// die gets in $a3 what is left there, which is the 3 when startEffect had nothing to do.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s16 size>
void falling(u32 base, u32 a3) {
    const Actor actor{base};
    if (((*actor.frame()).flags() & 4) && !(actor.flags() & 0x20000)) {
        startCounted(0x8014c038, size, base + 0x218);
        playNoteAt(Ptr<Bank>(read<u32>(base + 0x1834)), 0, 6, 60, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, 127);
        startEffect(3);
        a3 = read<u16>(0x801adc8a) ? 3 : leftoverA3();
    }
    if (!(actor.flags() & 2)) return;
    if (read<s16>(base + 0x1824) <= 0) {
        die(Ptr<Actor>(base), 0, 0, a3);
        return;
    }
    write<u16>(base + 0x175c, actor.number() ? 90 : 60);
    actor.state() = 20;
    giveAnimation(base, 29);
}

void fallDown(u32 actor, u32, u32, u32 leftover) { falling<1>(actor, leftover); }

// A bigger wave.
void fallDownBroken(u32 actor, u32, u32, u32 leftover) { falling<2>(actor, leftover); }

}  // namespace

PORT(0x8013fd44, fallDown, fallDownBroken)
