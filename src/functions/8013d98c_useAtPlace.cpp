#include "ported.h"
#include "registry.h"

// 8013d98c  s32 useAtPlace(Actor* actor)
//
// Two animations one after the other and what happens at the end of the first, called again and again: 64 and 65, or 66 and 67 when the halfword at +668h of the scene isn't zero, which is when the gauge of the use of power is full. All with setAnimation (8012d2b4h) at the usual speed.
// Bit 14 of the flags says it has begun. Without it: the first one starts, with the pose going over from the one before (bit 6), and the bit is set.
// During the first one, as it reaches frame 2, a sound, number 3 or, with the gauge full, 6 of the bank the word at 801bfa08h points at, on the next voice, and raiseGauge (80149360h) by 120. When it has ended, by bit 1 of the flags, checkEvents (801262a8h) for the cause 60002h, so whatever there is to use here starts.
// Then the second animation, with bit 2 of the flags set. When there was something, bit 17 is cleared for that and set again behind it, so that the animation stands still.
// When the second has ended, or any other, bit 14 is cleared and the result is 0. Otherwise it is 1.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 when>
s32 use(u32 base) {
    const Actor actor{base};
    Ref<u16> full{c_scene.address() + 0x668};
    if (!(actor.flags() & 0x4000)) {
        actor.flags() |= 0x40;
        takeUsualSpeed(base);
        giveAnimation(base, full ? 66 : 64);
        actor.flags() |= 0x4000;
        return 1;
    }
    if (actor.animation() != 64 && actor.animation() != 66) {
        if (!(actor.flags() & 2)) return 1;
        actor.flags() &= ~0x4000u;
        return 0;
    }
    if (reaches(base, when)) {
        playBank(Ptr<Bank>(read<u32>(0x801bfa08)), 0, full ? 6 : 3, -1);
        raiseGauge(120);
    }
    if (!(actor.flags() & 2)) return 1;
    const bool found = checkEvents(c_scene, 0x60002);
    if (found) actor.flags() &= ~0x20000u;
    actor.flags() |= 4;
    takeUsualSpeed(base);
    giveAnimation(base, full ? 67 : 65);
    if (found) actor.flags() |= 0x20000;
    return 1;
}

}  // namespace

s32 game::useAtPlace(u32 actor) { return use<2>(actor); }

namespace {

// A frame late.
s32 useAtPlaceBroken(u32 actor) { return use<3>(actor); }

}  // namespace

PORT(0x8013d98c, useAtPlace, useAtPlaceBroken)
