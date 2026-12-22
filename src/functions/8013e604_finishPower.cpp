#include "ported.h"
#include "registry.h"

// 8013e604  s32 finishPower(Scene* scene, Actor* actor, unused, u32 leftover)
//
// The last function for the use of power, for state 8, after followPower (8013e3c8h). takeHit (801404b4h) first: after a hit the sound on voice 0 stops (80130970h) and the result is 1, but nothing is spent. Else it is 0, and 75 is spent (801461c4h). When the animation has ended, by bit 1 of the flags, also all of the rest, 600,
// jumpBack (801476f4h) with 8, and the state becomes 0. The sound isn't stopped then.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 last>
s32 giveUp(u32 base, u32 leftover) {
    const Actor actor{base};
    if (takeHitWith(base, base, leftover)) {
        stopVoice0();
        return 1;
    }
    spend(base, 75);
    if (!(actor.flags() & 2)) return 0;
    spend(base, last);
    jumpInHistory(8);
    actor.state() = 0;
    return 0;
}

}  // namespace

s32 game::finishPower(u32, u32 actor, u32, u32 leftover) { return giveUp<600>(actor, leftover); }

namespace {

// Keeps the rest.
s32 finishPowerBroken(u32, u32 actor, u32, u32 leftover) { return giveUp<0>(actor, leftover); }

}  // namespace

PORT(0x8013e604, finishPower, finishPowerBroken)
