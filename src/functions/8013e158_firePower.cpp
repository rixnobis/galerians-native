#include "ported.h"
#include "registry.h"

// 8013e158  s32 firePower(Scene* scene, Actor* actor, unused, u32 leftover)
//
// The third function for the use of power, for state 10: the moment it hits. First takeHit (801404b4h): after a hit the sound on voice 0 stops (80130970h), all of the charge, 600, is spent (801461c4h), and the result is 1. In every other case it is 0.
// At one frame of the animation, in the first tenth of it: 4 for drug 0 with animation 56, 6 with 62 and 3 with any other, 3 for drug 1 and 1 for drug 2; it goes to the halfword at +176ch, and for another drug, or 0, what is there counts, with 0 for never. Then
//   for drug 0 something to be seen, by startCounted: the function 80150638h with 8 for animation 56 and 6 for another, and the actor,
//   pickTargets (80148bb4h) with 1 for drug 1, 5 for drug 2 and else 0, and 0,
//   playHitSound (8013165ch) for the one that finds, or if there is none number 2 of the first bank at the word at 801bfa08h, and the state becomes 7.
//
// Side effects: those.

using namespace game;

namespace {

template <s16 shown>
s32 fire(u32 scene, u32 base, u32 leftover) {
    const Actor actor{base};
    const s16 drug = drugInUse(scene), animation = actor.animation();
    if (losesPower(base, leftover)) return 1;
    if (drug == 0) actor.hitDelay() = animation == 56 ? 4 : animation == 62 ? 6 : 3;
    if (drug == 1) actor.hitDelay() = 3;
    if (drug == 2) actor.hitDelay() = 1;
    const s16 when = actor.hitDelay();
    if (!when || !reaches(base, when)) return 0;
    if (drug == 0) startCounted(0x80150638, actor.animation() == 56 ? shown : 6, base);
    const s16 target = pickTargets(drug == 1 ? 1 : drug == 2 ? 5 : 0, 0);
    if (target != -1) {
        playHitSound(base, c_actors + target);
    } else {
        playBank(Ptr<Bank>(read<u32>(0x801bfa08)), 0, 2, -1);
    }
    actor.state() = 7;
    return 0;
}

}  // namespace

s32 game::firePower(u32 scene, u32 actor, u32, u32 leftover) { return fire<8>(scene, actor, leftover); }

namespace {

// Shows the smaller one.
s32 firePowerBroken(u32 scene, u32 actor, u32, u32 leftover) { return fire<6>(scene, actor, leftover); }

}  // namespace

PORT(0x8013e158, firePower, firePowerBroken)
