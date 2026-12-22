#include "ported.h"
#include "registry.h"

// 8013e3c8  s32 followPower(Scene* scene, Actor* actor, unused, u32 leftover)
//
// The fourth function for the use of power, for state 7, after it hit. First takeHit (801404b4h): after a hit the sound on voice 0 stops (80130970h), all of the charge, 600, is spent (801461c4h), and the result is 1. In every other case it is 0.
// For drug 0 with the most charge there is, by the halfword at +1830h and timesTwoHundred (80146200h), it only waits for frame 20 of the animation, in the first tenth of it, and the state becomes 8.
// Otherwise it waits for the end of the animation, by bit 1 of the flags, and starts another with setAnimation (8012d2b4h), with bit 2 of the flags and the usual speed:
//   for drug 0 with charge left, +182eh, it goes off once more: 63, the charge is written down at +1830h, the pattern at 80192fd0h for the pad (80165b84h), 120 spent, state 10
//   for drug 0 without 59, and for another 59 and its number, state 8
//
// Side effects: those.

using namespace game;

namespace {

template <s32 frame>
s32 follow(u32 scene, u32 base, u32 leftover) {
    const Actor actor{base};
    const Ref<s16> charge{base + 0x182e};
    Ref<s16> fired{base + 0x1830};
    const s16 drug = drugInUse(scene);
    if (losesPower(base, leftover)) return 1;
    if (drug == 0 && timesTwoHundred() == fired) {
        if (reaches(base, frame)) actor.state() = 8;
        return 0;
    }
    if (!(actor.flags() & 2)) return 0;
    actor.flags() |= 4;
    takeUsualSpeed(base);
    if (drug == 0 && charge > 0) {
        giveAnimation(base, 63);
        fired = s16(charge);
        startPattern(0x80192fd0);
        spend(base, 120);
        actor.state() = 10;
    } else {
        giveAnimation(base, drug + 59);
        actor.state() = 8;
    }
    return 0;
}

}  // namespace

s32 game::followPower(u32 scene, u32 actor, u32, u32 leftover) { return follow<20>(scene, actor, leftover); }

namespace {

// A frame late.
s32 followPowerBroken(u32 scene, u32 actor, u32, u32 leftover) { return follow<21>(scene, actor, leftover); }

}  // namespace

PORT(0x8013e3c8, followPower, followPowerBroken)
