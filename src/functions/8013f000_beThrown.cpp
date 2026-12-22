#include "ported.h"
#include "registry.h"

// 8013f000  s32 beThrown(Actor* actor, unused, unused, u32 leftover)
//
// A turn of an actor in state 35, thrown away by the one that held it (beHeld, 8013e928h). When it lands, by bit 2 of the halfword at +62h of the animation's frame, and only with bit 17 of the flags clear:
//   Kinds 0 and 36, the player's: pattern 14 for the pad (80165b18h), and hurt (80143fcch) by 40 in animation 83 and by 20 in 82. A sound with playNoteOf (8012fc18h) from the first bank at the word at 801bfa08h, tone 0, key 60, volume 100, program 1, or 6 when the halfword at +668h of the scene is 1, which is when the gauge of the use of
//   power is full.
//   All: a cry with playBank (8012fa98h) from the second bank at the address in the word at 801bfa2ch, number 2, or 3 without health; the function 8014c038h with 1 and the actor's +218h as a task, if there is room (startCounted); and startEffect (80124624h) with 6.
// When the animation has ended, by bit 1 of the flags, the actor turns by 384 in animation 83 and by 2048 in 88, the halfword at +1814h, 4096 to a turn. With health left it gets up: for 90 frames, or 60 for the player's number 0, in the halfword at +175ch, state 20 and animation 29 (setAnimation, 8012d2b4h). Without, it dies (die, 80143e74h).
// hurt and die pass on what is in $a3; for die after a landing that is what startEffect leaves, or the 6 when an effect is going on already.
// Returns 0.
//
// Side effects: those.

using namespace game;

namespace {

template <u16 turn>
s32 land(u32 base, u32 a3) {
    const Actor actor{base};
    const auto isAlive = [&] { return read<s16>(base + 0x1824) > 0; };
    if (((*actor.frame()).flags() & 4) && !(actor.flags() & 0x20000)) {
        if (actor.kind() == 0 || actor.kind() == 36) {
            startPatternNumber(14);
            if (actor.animation() == 83) hurt(Ptr<Actor>(base), 40, 0, a3);
            if (actor.animation() == 82) hurt(Ptr<Actor>(base), 20, 0, a3);
            playNoteOf(Ptr<Bank>(read<u32>(0x801bfa08)), 0, 0, read<u16>(0x801af970) == 1 ? 6 : 1, 60, 100, -1);
        }
        playBank(Ptr<Bank>(read<u32>(0x801bfa2c)), 1, isAlive() ? 2 : 3, -1);
        startCounted(0x8014c038, 1, base + 0x218);
        startEffect(6);
        // startEffect puts its argument there before it looks whether there is anything to do.
        a3 = read<u16>(0x801adc8a) ? 6 : leftoverA3();
    }
    if (!(actor.flags() & 2)) return 0;
    const s16 animation = actor.animation();
    actor.heading() = (actor.heading() + (animation == 83 ? turn : animation == 88 ? 2048 : 0)) & 0xfff;
    if (isAlive()) {
        write<u16>(base + 0x175c, actor.number() ? 90 : 60);
        actor.state() = 20;
        giveAnimation(base, 29);
    } else {
        die(Ptr<Actor>(base), 0, 0, a3);
    }
    return 0;
}

s32 beThrown(u32 actor, u32, u32, u32 leftover) { return land<384>(actor, leftover); }

s32 beThrownBroken(u32 actor, u32, u32, u32 leftover) { return land<385>(actor, leftover); }

}  // namespace

PORT(0x8013f000, beThrown, beThrownBroken)
