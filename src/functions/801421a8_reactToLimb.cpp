#include "ported.h"
#include "registry.h"

// 801421a8  void reactToLimb(Actor* actor, unused, s16 amount, u32 leftover)
//
// What being hit by another actor's limb does to an actor. The other one is the one whose number is at +1774h, doing the animation at +1776h, and the kind of the hit is the byte at +8 of what the word at +1750h points at.
// Each has a pattern of the pad's vibration (startPatternNumber, 80165b18h), and most a sound of their own, with playNoteOf (8012fc18h) from the bank of the other actor, +1834h and the halfword at +1838h, always tone 0 and volume 127:
//   0        pattern 17; from kind 9 with animation 84 pattern 13 and program 10, key 60
//   1        pattern 17; from kind 9 with animation 85 pattern 11 and program 8, key 60; from kind 14 with 87 also program 9, key 45, and from kind 13 with 84 program 9, key 60
//   2        pattern 1
//   3        pattern 8
//   4        program 3, key 64, pattern 5
//   5        pattern 6, program 7, key 64, and if there is room (startCounted) a task with the function 80156ddch, 5 and the other actor's +6dch
//   6        pattern 0
//   7        pattern 19
//   others   nothing
// Then the animation. Kind 7 has 89, for 300 frames, in the halfword at +175ch, kind 1 has 26 for 20, and the others 2 or 3 by rand, for 20 as well. hurtAndTurn (801434f4h) comes in here, with the amount, and 1 for the kinds 1 and 7, and -1 for the others. After kind 6 also
// raiseGauge (80149360h) by 19980.
// The state becomes 12, or 14 for kind 1, and half of the time there is a cry, number 2 with play (8012fa98h) from the actor's own bank, +183ch and the halfword at +1840h. With no health left it is always 14, with animation 26 and cry 3.
// The animation starts with setAnimation (8012d2b4h) at speed 100. Last, for every kind that hadn't a sound of its own, program 3, key 60, the same way.
// What hurtAndTurn gets in $a3 is what this had, or what the functions before leave there.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 frames>
void reactAs(u32 base, s16 amount, u32 a3) {
    const Actor actor{base}, other = c_actors[s16(actor.hitter())];
    bool silent = true;
    const auto sound = [&](u8 program, u8 key) {
        playNoteOf(Ptr<Bank>(read<u32>(other.base + 0x1834)), read<s16>(other.base + 0x1838), 0, program, key, 127, -1);
        silent = false;
        a3 = leftoverA3();
    };
    const auto cry = [&](s16 which) { playBank(Ptr<Bank>(read<u32>(base + 0x183c)), read<s16>(base + 0x1840), which, -1); };
    const auto suffer = [&](u16 count, s16 always) {
        write<u16>(base + 0x175c, count);
        hurtAndTurn(Ptr<Actor>(base), amount, always, a3);
    };
    const u8 hit = read<u8>(actor.hitBy() + 8);
    const s16 kind = other.kind(), attack = actor.hitterAnimation();
    s16 animation = 0;
    u16 state = 12;
    if (hit == 7) {
        startPatternNumber(19);
        animation = 89;
        suffer(300, 1);
    } else if (hit == 1) {
        if (kind == 9 && attack == 85) {
            startPatternNumber(11);
            sound(8, 60);
        } else {
            startPatternNumber(17);
            if (kind == 14 && attack == 87) sound(9, 45);
            if (kind == 13 && attack == 84) sound(9, 60);
        }
        animation = 26;
        state = 14;
        suffer(20, 1);
    } else {
        if (hit == 0) {
            const bool isSpecial = kind == 9 && attack == 84;
            startPatternNumber(isSpecial ? 13 : 17);
            if (isSpecial) sound(10, 60);
        } else if (hit == 2) {
            startPatternNumber(1);
        } else if (hit == 3) {
            startPatternNumber(8);
        } else if (hit == 4) {
            sound(3, 64);
            startPatternNumber(5);
        } else if (hit == 5) {
            startPatternNumber(6);
            sound(7, 64);
            startCounted(0x80156ddc, 5, other.base + 0x6dc);
            a3 = leftoverA3();
        } else if (hit == 6) {
            startPatternNumber(0);
        }
        animation = randKeeping(a3) % 2 + 2;
        suffer(frames, -1);
        if (hit == 6) raiseGauge(19980);
    }
    write<u16>(base + 0x74, 100);
    if (read<s16>(base + 0x1824) > 0) {
        actor.state() = state;
        if (!(library::rand() & 1)) cry(2);
    } else {
        animation = 26;
        actor.state() = 14;
        cry(3);
    }
    giveAnimation(base, animation);
    if (silent) sound(3, 60);
}

}  // namespace

void game::reactToLimb(u32 actor, u32, s16 amount, u32 leftover) { reactAs<20>(actor, amount, leftover); }

namespace {

// A frame longer.
void reactToLimbBroken(u32 actor, u32, s16 amount, u32 leftover) { reactAs<21>(actor, amount, leftover); }

}  // namespace

PORT(0x801421a8, reactToLimb, reactToLimbBroken)
