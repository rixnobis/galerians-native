#include "ported.h"
#include "registry.h"

// 8013e928  s32 beHeld(Actor* actor)
//
// A turn of an actor in state 34, in the grip of another one, whose number is the halfword at +1774h. Each time stopVoice0 (80130970h), and spend (801461c4h) with 600. Then by the animation:
//   81       when it has ended, by bit 1 of the flags, 83 comes next (setAnimation, 8012d2b4h) at the usual speed, with bit 2 of the flags. That is all for this turn, whether it has or not
//   83       ends at frame 11
//   88       is hit at frames 13, 27 and 42, by 8, and ends at 74
//   others   is hit at frames 19, 26 and 49, by 4, and ends at 50
// "At frame n" is n frames behind the start of the animation and in the first tenth of one. A hit is a sound with playNoteAt (80130cfch) from the bank of the other one, the word at +1834h, where that one is: tone 0, key 55, and program 9 and volume 75, or in the last line volume 127 and program 10, 10 and 8; and hurt (80143fcch).
// The player cries, with playBank (8012fa98h) from the second bank at the address in the word at 801bfa2ch: number 2 half of the time, by rand, at 13, 19 and 26, and at 42 always, number 3 without health.
// From the last frame on the state becomes 35 and bit 20 of the flags is cleared. When the animation has ended it stands (stand, 80143c94h).
// hurt passes on what is in $a3 after the sound.
// Returns 0.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 lastFrame>
s32 hold(u32 base) {
    const Actor actor{base}, other = c_actors[s16(actor.hitter())];
    stopVoice0();
    spend(base, 600);
    const auto isHit = [&](s32 frame, u8 program, u8 volume, s16 amount) {
        if (!reaches(base, frame)) return false;
        playNoteAt(Ptr<Bank>(read<u32>(other.base + 0x1834)), 0, program, 55, -1, other.position()[0] >> 12, other.position()[2] >> 12, volume);
        hurt(Ptr<Actor>(base), amount, 0, leftoverA3());
        return true;
    };
    const auto cry = [](s16 which) { playBank(Ptr<Bank>(read<u32>(0x801bfa2c)), 1, which, -1); };
    const auto mayCry = [&] {
        if (library::rand() & 1) cry(2);
    };
    const s16 animation = actor.animation();
    s32 last;
    if (animation == 81) {
        if (actor.flags() & 2) {
            takeUsualSpeed(base);
            actor.flags() |= 4;
            giveAnimation(base, 83);
        }
        return 0;
    }
    if (animation == 83) {
        last = 11;
    } else if (animation == 88) {
        if (isHit(13, 9, 75, 8)) mayCry();
        isHit(27, 9, 75, 8);
        if (isHit(42, 9, 75, 8)) cry(read<s16>(base + 0x1824) > 0 ? 2 : 3);
        last = 74;
    } else {
        if (isHit(19, 10, 127, 4)) mayCry();
        if (isHit(26, 10, 127, 4)) mayCry();
        isHit(49, 8, 127, 4);
        last = lastFrame;
    }
    if (frameNumber(base) >= last) {
        actor.state() = 35;
        actor.flags() &= ~0x100000u;
    }
    if (actor.flags() & 2) stand(base);
    return 0;
}

s32 beHeld(u32 actor) { return hold<50>(actor); }

// A frame later.
s32 beHeldBroken(u32 actor) { return hold<51>(actor); }

}  // namespace

PORT(0x8013e928, beHeld, beHeldBroken)
