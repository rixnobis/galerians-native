#include "ported.h"
#include "registry.h"

// 8013de24  s32 chargePower(Scene* scene, Actor* actor, unused, u32 leftover)
//
// The second function for the use of power, for state 6: it charges. First takeHit (801404b4h): after a hit the sound on voice 0 stops (80130970h), all of the charge, 600, is spent (801461c4h), and the result is 1. In every other case it is 0.
// raiseLevel (801657b8h) gets 0, 1 and 40 plus the charge at +182eh * 255 / 600, at most 255.
// With nothing left of the drug in use, the word at +670h + 4 * its number of the scene, or when action 9 of isPressed (80165cech) isn't held any more, by the buttons at +181ch, it is given up: animation 50 and up, by the drug, the usual speed, bits 2 and 6 of the flags, state 9.
// Otherwise bendVoice0 (801308e8h) with 4 and the charge, bit 2 of the flags, the usual speed, and:
//   Action 7 is held and there is a charge: it goes off. The sound stops, chargeFeedback (8013dbe8h), bit 10 of the flags is cleared, bit 6 set, state 10. Animations and what is spent: for drug 0 with the most charge there is (80146200h) 56 and 600, with less 62 and 120, and both put 3 in the halfword at +175eh; for drug 1
//   57, for others 58, and 600. The first and the last have sound 6 of the second bank at the word at 801bfa2ch.
//   Else: with bit 10 of the flags chargeUp (801460c4h) with the number of the drug, and for drug 2 pickTargets (80148bb4h) with 4 and 0, and 8014632ch with the scene at 801af308h and the actor, which isn't ported. When the animation has ended, by bit 1 of the flags, the one of this state again: 53 and up.
// The animations start with setAnimation (8012d2b4h).
//
// Side effects: those.

using namespace game;

namespace {

template <s32 most>
s32 charge(u32 scene, u32 base, u32 leftover) {
    const Actor actor{base};
    const Ref<s16> charge{base + 0x182e};
    const s16 drug = drugInUse(scene);
    if (losesPower(base, leftover)) return 1;
    const s16 level = charge * 255 / 600 + 40;
    raiseLevel(0, 1, level <= most ? level : 255);

    const bool isEmpty = read<s32>(scene + 0x670 + drug * 4) <= 0;
    if (isEmpty || !u16(isPressed(9, actor.held()))) {
        actor.flags() |= 0x44;
        takeUsualSpeed(base);
        giveAnimation(base, drug + 50);
        actor.state() = 9;
        return 0;
    }
    bendVoice0(s16(actor.number()), 4, charge);
    actor.flags() |= 4;
    takeUsualSpeed(base);
    if (u16(isPressed(7, actor.held())) && charge) {
        const auto sound = [] { playBank(Ptr<Bank>(read<u32>(0x801bfa2c)), 1, 6, -1); };
        stopVoice0();
        chargeFeedback(Ptr<Actor>(base));
        actor.flags() &= ~0x400u;
        s16 animation = 57;
        if (drug == 0) {
            const bool isFull = charge == timesTwoHundred();
            animation = isFull ? 56 : 62;
            spend(base, isFull ? 600 : 120);
            if (isFull) sound();
            write<u16>(base + 0x175e, 3);
        } else {
            if (drug != 1) {
                animation = 58;
                sound();
            }
            spend(base, 600);
        }
        actor.flags() |= 0x40;
        giveAnimation(base, animation);
        actor.state() = 10;
        return 0;
    }
    if (actor.flags() & 0x400) {
        chargeUp(base, drug);
        if (drug == 2) {
            pickTargets(4, 0);
            call(0x8014632c, c_scene, base);
        }
    }
    if (actor.flags() & 2) giveAnimation(base, drug + 53);
    return 0;
}

}  // namespace

s32 game::chargePower(u32 scene, u32 actor, u32, u32 leftover) { return charge<255>(scene, actor, leftover); }

namespace {

// Goes to the most early.
s32 chargePowerBroken(u32 scene, u32 actor, u32, u32 leftover) { return charge<200>(scene, actor, leftover); }

}  // namespace

PORT(0x8013de24, chargePower, chargePowerBroken)
