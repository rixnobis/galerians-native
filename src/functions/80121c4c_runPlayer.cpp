#include "ported.h"
#include "registry.h"

// 80121c4c  void runPlayer(Scene* scene, Actor* player, unused, u32 leftover)
//
// A turn of the player's, the function runHandler (8013b7e8h) calls for it: what the buttons do, by the state. All buttons are asked for with isPressed (80165cech), "held" by +181ch and "pressed" by those that went down, +181eh.
// First the health, +1824h, goes to the halfword at +66ah of the scene. With bit 17 of the player's flags that is all. The halfword at 80191280h, which takeDrug sets, becomes zero as soon as action 9 isn't held. Bit 24 of the flags, a step to the side, is cleared when the animation has ended, bit 1.
// By the state:
//   0, 1  see below                    2  swing (8013e6c8h)          3  strike (8013e734h)        4  recover (8013e7d0h)
//   5  the heading goes toward +1812h with turnHeading (8012ce0ch), by the halfword at 80191284h, which counts down to 1, then readyPower (8013dcfch)
//   6  for action 10, pressed, the function 80122894h, which isn't ported, then chargePower (8013de24h)
//   7  followPower (8013e3c8h)         8  finishPower (8013e604h)    9  putAwayPower (8013e598h)  10  firePower (8013e158h)
//   12  stagger (8013f230h)            13  8013f50ch, not ported     14  suffer (8013f558h)       20  lieStunned (8013fe80h)
//   22  leaveState (8014006ch)         34  8013e928h, not ported     35  8013f000h, not ported
//   24  dead: in animation 80, at frame 73, playNoteOf (8012fc18h) with the first bank at the word at 801bfa08h, program 6, key 60, volume 120, and at frame 60 number 1 of the second bank at 801bfa2ch
//   others  nothing
// States 0 and 1, standing and going. Each of these ends the turn when it did something:
//   The two words at 801c1760h become zero. With bit 3 of the flags it only stands (stand, 80143c94h). takeHit (801404b4h).
//   When the gauge of the use of power is full, 1 in the halfword at 801af970h: without health the player dies, with animation 80 (setAnimation, 8012d2b4h), setHealth (80147bfch) with 24, and state 24. Else, whenever the counter of frames at 801e2282h is a multiple of a number from 20 to 35, by rand, and the halfword at
//     8019322ch is zero, the function 80155524h with one bit of 0 to 30, by rand, and the player (startCounted), and playNote (8012fe14h) with the bank at 801bfa08h: tone 0, program 2, key 60, volume 20. And always the charge, +182eh and +1830h, is the most there is (80146200h), pickTargets (80148bb4h) with 3 and 0, and the
//     halfword at 801c2fa4h, which is +182ch, becomes 2.
//   With any other value progressStage (80149330h) is asked. When it says 1, and action 9 is held but wasn't before, by 80191280h, tryEvent (80122a94h).
//   Unless the player faces an enemy all the time, the halfword at 80191274h: useAtPlace (8013d98ch), when it is in the middle of that, bit 14 of the flags, or for action 8, pressed.
//   With the gauge not full, or the halfword at +0a9ch of the scene not zero: for the actions 5 and 0, or 4, held, but not in a step to the side while facing an enemy, the word at 80191278h goes up by one, raiseGauge (80149360h) with 19, and goFourth (801438c4h), which so is running.
//   With it not full, action 9 held but not before, and progressStage not 1: -1 to the halfword at 80191282h, 8 to the one at 80191284h, aim (801226a4h) and takeDrug (80143838h).
//   Action 11, pressed, changes bit 24 of the scene's word at +0ae8h. This one doesn't end it, nor does turning.
//   Not facing an enemy: actions 3 and 2, held, without action 1, turn the heading down and up by +181ah, and set bit 18 of the flags, which has stand show it. In state 1 it goes to the end from here.
//   Facing one: turnToActor (8012cea4h) with 8 and 1. In a step to the side that is all. In state 1 it goes to the end. Actions 3 and 2, held, begin a step, bit 24, at the usual speed: animations 78 and 79, the other way around when the pose is mirrored, bit 0 of the flags, or when the frame of the animation has bit 14 at +62h and
//     it isn't.
//   Actions 0 and 1, held, which so are forward and back: the word at 8019127ch goes up by one, raiseGauge with 9, and goSecond (80143a44h) or goThird (80143b58h) with 0.
//   The end: without bit 8 of the flags the player stands (stand).
// What takeHit, tryEvent and the functions of the other states get in $a3 is what this had, but for state 6. What setHealth gets when the player dies is what working out the pose left there. The task that starts doesn't read it, and here it may be something else when a wall was in the way.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

struct Turn {
    u32 scene, base, a3;
    Actor player{base};
    s32 stage = 0;

    bool held(u32 action) const { return u16(isPressed(action, player.held())); }
    bool pressed(u32 action) const { return u16(isPressed(action, player.pressed())); }
    static Ref<u16> full() { return Ref<u16>(0x801af970); }
    static bool facesEnemy() { return read<u16>(0x80191274); }
    static bool heldBefore() { return read<u16>(0x80191280); }
    static void count(u32 counter) { write<u32>(counter, read<u32>(counter) + 1); }

    void die() const {
        player.flags() |= 0x40;
        takeUsualSpeed(base);
        giveAnimation(base, 80);
        setHealth(Ptr<Actor>(base), 24, 0, leftoverA3());
        player.state() = 24;
    }

    void burn() const {
        const s32 every = (library::rand() & 15) + 20;
        if (read<u16>(0x801e2282) % every == 0 && !read<u16>(0x8019322c)) {
            if (read<s16>(0x80193250) < 6) startCounted(0x80155524, 1 << (library::rand() % 31), base);
            playNote(Ptr<Bank>(read<u32>(0x801bfa08)), 0, 2, 60, 20, 20, -1);
        }
        const s16 most = timesTwoHundred();
        write<u16>(base + 0x182e, most);
        write<u16>(base + 0x1830, most);
        pickTargets(3, 0);
        write<u16>(0x801c2fa4, 2);
    }

    void turnBy(s32 sign) const {
        player.flags() |= 0x40000;
        player.heading() = (player.heading() + sign * read<u16>(base + 0x181a)) & 0xfff;
    }

    bool stepsAside(bool down, s16 straight, s16 mirrored) const {
        if (!down) return false;
        const bool other = (*player.frame()).flags() & 0x4000;
        const bool isMirrored = (player.flags() & 1) != other;
        player.flags() |= 0x1000000;
        takeUsualSpeed(base);
        giveAnimation(base, isMirrored ? mirrored : straight);
        return true;
    }

    // Standing and going. True when the turn is over.
    template <s32 amount>
    bool goes() {
        if (takeHitWith(base, base, a3)) return true;
        if (full() == 1) {
            if (!read<u16>(base + 0x1824)) {
                die();
                return true;
            }
            burn();
        } else {
            stage = s16(progressStage());
            if (stage == 1 && !heldBefore() && held(9) && tryEvent(0, 0, 0, a3)) return true;
        }
        if (!facesEnemy() && (player.flags() & 0x4000 || pressed(8)) && useAtPlace(base)) return true;
        if (!full() || read<u16>(scene + 0xa9c)) {
            if (((held(5) && held(0)) || held(4)) && !(facesEnemy() && player.flags() & 0x1000000)) {
                count(0x80191278);
                raiseGauge(amount);
                if (goFourth(base)) return true;
            }
        }
        if (!full() && !heldBefore() && held(9) && stage != 1) {
            write<u16>(0x80191282, 0xffff);
            write<u16>(0x80191284, 8);
            aim(Ptr<Actor>(base));
            takeDrug(scene, base);
            return true;
        }
        if (pressed(11)) write<u32>(scene + 0xae8, read<u32>(scene + 0xae8) ^ 0x1000000);

        if (!facesEnemy()) {
            if (held(3) && !held(1)) turnBy(-1);
            if (held(2) && !held(1)) turnBy(1);
            if (player.state() == 1) return false;
        } else {
            turnToActor(Ptr<Actor>(base), 8, 1);
            if (player.flags() & 0x1000000) return true;
            if (player.state() == 1) return false;
            if (held(3)) return stepsAside(true, 78, 79);
            if (stepsAside(held(2), 79, 78)) return true;
        }
        if (held(0)) {
            count(0x8019127c);
            raiseGauge(9);
            if (goSecond(base)) return true;
        }
        if (held(1)) {
            count(0x8019127c);
            raiseGauge(9);
            if (goThird(base, 0)) return true;
        }
        return false;
    }

    void lies() const {
        if (player.animation() != 80) return;
        if (reaches(base, 73)) playNoteOf(Ptr<Bank>(read<u32>(0x801bfa08)), 0, 0, 6, 60, 120, -1);
        if (reaches(base, 60)) playBank(Ptr<Bank>(read<u32>(0x801bfa2c)), 1, 1, -1);
    }

    template <s32 amount>
    void run() {
        write<u16>(scene + 0x66a, read<u16>(base + 0x1824));
        if (player.flags() & 0x20000) return;
        if (!held(9)) write<u16>(0x80191280, 0);
        if ((player.flags() & 0x1000002) == 0x1000002) player.flags() &= ~0x1000000u;
        const auto inGuest = [&](u32 function) { call(function, base, 0, 0, a3); };
        switch (player.state()) {
            case 0:
            case 1:
                write<u32>(0x801c1760, 0);
                write<u32>(0x801c1764, 0);
                if (player.flags() & 8) return stand(base);
                if (goes<amount>()) return;
                if (!(player.flags() & 0x100)) stand(base);
                return;
            case 2: swing(base, 0, 0, a3); return;
            case 3: strike(base, 0, 0, a3); return;
            case 4: recover(base, 0, 0, a3); return;
            case 5: {
                Ref<s16> steps{0x80191284};
                turnHeading(Ptr<Actor>(base), steps, read<u16>(base + 0x1812));
                if (steps >= 2) steps -= 1;
                readyPower(scene, base, 0, a3);
                return;
            }
            case 6:
                if (pressed(10)) {
                    call(0x80122894, base);
                    a3 = leftoverA3();
                }
                chargePower(scene, base, 0, a3);
                return;
            case 7: followPower(scene, base, 0, a3); return;
            case 8: finishPower(scene, base, 0, a3); return;
            case 9: putAwayPower(scene, base); return;
            case 10: firePower(scene, base, 0, a3); return;
            case 12: stagger(base, 0, 0, a3); return;
            case 13: return inGuest(0x8013f50c);
            case 14: suffer(base, 0, 0, a3); return;
            case 20: lieStunned(base, 0, 0, a3); return;
            case 22: leaveState(Ptr<Actor>(base)); return;
            case 24: return lies();
            case 34: return inGuest(0x8013e928);
            case 35: return inGuest(0x8013f000);
        }
    }
};

void runPlayer(u32 scene, u32 player, u32, u32 leftover) { Turn{scene, player, leftover}.run<19>(); }

// Running costs less.
void runPlayerBroken(u32 scene, u32 player, u32, u32 leftover) { Turn{scene, player, leftover}.run<9>(); }

}  // namespace

PORT(0x80121c4c, runPlayer, runPlayerBroken)
