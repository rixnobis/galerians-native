#include "ported.h"
#include "registry.h"

// 8013dcfc  s32 readyPower(Scene* scene, Actor* actor, unused, u32 leftover)
//
// The first of six functions for the use of power, for state 5, which takeDrug (80143838h) begins. First takeHit (801404b4h): after a hit the sound on voice 0 stops (80130970h), all of the charge, 600, is spent (801461c4h), and the result is 1. In every other case it is 0.
// When the animation of that has ended, by bit 1 of the flags: note 4 on voice 0 (8013082ch), the usual speed, and bit 2 of the flags, unless the animation is 47. Then, as long as action 9 of isPressed (80165cech) is held, by the buttons at +181ch, the animation 53 and up, by
// the drug, the word at +66ch of the scene, and state 6, in which the power charges; if it isn't, 50 and up, and state 9, in which it is given up. The animations start with setAnimation (8012d2b4h).
//
// Side effects: those.

using namespace game;

namespace {

}  // namespace

bool game::losesPower(u32 actor, u32 leftover) {
    if (!takeHitWith(actor, actor, leftover)) return false;
    stopVoice0();
    spend(actor, 600);
    return true;
}

namespace {

template <s16 charging>
s32 ready(u32 scene, u32 base, u32 leftover) {
    const Actor actor{base};
    if (losesPower(base, leftover)) return 1;
    if (!(actor.flags() & 2)) return 0;
    playVoice0(s16(actor.number()), 4);
    takeUsualSpeed(base);
    if (actor.animation() != 47) actor.flags() |= 4;
    const bool held = u16(isPressed(9, actor.held()));
    giveAnimation(base, drugInUse(scene) + (held ? charging : 50));
    actor.state() = held ? 6 : 9;
    return 0;
}

}  // namespace

s32 game::readyPower(u32 scene, u32 actor, u32, u32 leftover) { return ready<53>(scene, actor, leftover); }

namespace {

// The animation before.
s32 readyPowerBroken(u32 scene, u32 actor, u32, u32 leftover) { return ready<52>(scene, actor, leftover); }

}  // namespace

PORT(0x8013dcfc, readyPower, readyPowerBroken)
