#include "ported.h"
#include "registry.h"

// 80140fe4  s32 reactToFire(Actor* actor, unused, s16 amount, u32 leftover)
//
// What being hit does to an actor, one of the functions for it: this one is for the kinds of hit 1 and 10, and what it does is set the actor on fire. For how long it burns goes to the halfword at +1786h, and which animation comes after that one to the halfword at +1788h (see burnOn, 801418d0h).
// How strong it is, the halfword at +175ah, decides, against a full strength of 400, or 200 when the halfword at +178ah isn't zero. Something to be seen is a task with the actor, if there is room (startCounted): "smoke" is the function 8014ca40h with 5, for 68, and "fire n" 8014d2cch with n.
// "Hurts" is hurtAndTurn (801434f4h) with the amount and -1, and comes after those. "Cries" is playNoteAt (80130cfch) where the actor is, from the second bank of those the word at +183ch points at: tone 0, key 60, volume 100, and a program. Animations are started with setAnimation (8012d2b4h).
// Kind 6:
//   under 100             smoke, and the result is 0
//   otherwise             cries, 2, or 3 when the amount is all the health it has; the word at +17cch, its height, becomes zero; hurts. Fire 1 from 200 on, and else fire 0, for 30. Speed 100: animation 90, state 12, 2000 frames in +175ch; or when it dies, fadeColours (80144fcch), animation 83, state 14. Returns 1
// Kind 33: nothing when the halfword at +1768h isn't zero, under 100 smoke, and otherwise the function 8015aa48h with 1, for 60. The result is 0.
// Any other: with bit 1 of the word at +1870h smoke, and the result is 0. Otherwise
//   bit 8 of the halfword at +62h of the animation's frame is set:
//     under half          smoke, animation 38, state 14
//     otherwise           fire 2 for 20, hurts, animation 39, and 35 after it, 2000 frames, state 14
//   it isn't, and all of these are 2000 frames and state 12:
//     under half          smoke, animation 10; 70 for kind 21, and 81 for 31
//     kind 21             for 86, 90 comes after it; fire 0, or 1 at full strength, and 3 or 4 when one of the halfwords at +139ah and +13a0h isn't zero; hurts, animation 78
//     bit 3 of +1870h     the function 80152ad0h with 50, for 50, -1 after it, animation 11
//     kind 4              the function 80159700h with 801fa2c0h, for 66, 86 after it, animation 88
//     all others          for 66, fire 0 and 12 after it, or fire 1 and 13 at full strength; hurts, animation 11
//   After those that hurt:
//     kind 21             without health 79 or 83, by rand, comes after it
//     kind 31             animation 81, or 82 and for 86 at full strength; without health 83, for 30, state 14
//     all others          without health fadeColours for animation 39, and for another one 14 or 15, by rand, comes after it
//   The speed is 50, and 100 for kind 21, but not for its animation 38. Last it cries, but not kinds 9 and 33, and with health left only half the time if it was in state 12 before: 2, or without health 3, and 8 for kinds 16, 17 and 18. Returns 1.
// hurtAndTurn and fadeColours pass on what is in $a3: what this was called with, or what the tasks and sounds leave there.
//
// Side effects: those.

using namespace game;

namespace {

template <s16 strongest>
struct Fire {
    Actor actor;
    u32 a3;

    u32 at(u32 offset) const { return actor.base + offset; }
    s32 health() const { return read<s16>(at(0x1824)); }
    s32 strength() const { return read<s16>(at(0x175a)); }
    bool has(u32 bit) const { return read<u32>(at(0x1870)) & bit; }
    void next(s16 animation) const { write<u16>(at(0x1788), animation); }
    void lasts(u16 frames) const { write<u16>(at(0x1786), frames); }

    void burns(u16 frames, u32 function, s32 what) {
        lasts(frames);
        startCounted(function, what, actor.base, a3);
    }
    void smokes() { burns(68, 0x8014ca40, 5); }
    void burns(u16 frames, s32 what) { burns(frames, 0x8014d2cc, what); }

    void falls() const { actor.state() = 14; }
    void stays() const {
        write<u16>(at(0x175c), 2000);
        actor.state() = 12;
    }
    void start(s16 animation, u16 speed) const {
        write<u16>(at(0x74), speed);
        giveAnimation(actor.base, animation);
    }
    void hurts(s16 amount) const { hurtAndTurn(Ptr<Actor>(actor.base), amount, -1, a3); }
    void cries(u8 program) {
        playNoteAt(Ptr<Bank>(read<u32>(at(0x183c)) + 28), 0, program, 60, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, 100);
        a3 = leftoverA3();
    }

    s32 kind6(s16 amount) {
        if (strength() < 100) {
            smokes();
            return 0;
        }
        const bool dies = health() - amount <= 0;
        cries(dies ? 3 : 2);
        write<u32>(at(0x17cc), 0);
        hurts(amount);
        if (dies) fadeColours(actor.base, 0, 0, a3);
        burns(30, strength() < 200 ? 0 : 1);
        start(dies ? 83 : 90, 100);
        if (dies) {
            falls();
        } else {
            stays();
        }
        return 1;
    }

    s32 kind33() {
        if (read<u16>(at(0x1768))) return 0;
        if (strength() < 100) {
            smokes();
        } else {
            burns(60, 0x8015aa48, 1);
        }
        return 0;
    }

    s32 any(s16 amount) {
        if (has(2)) {
            smokes();
            return 0;
        }
        const u16 before = actor.state();
        const s16 kind = actor.kind(), full = read<u16>(at(0x178a)) ? 200 : strongest;
        const bool isWeak = strength() < full / 2, isFull = strength() >= full;
        bool isHurt = false;
        s16 animation;
        if ((*actor.frame()).flags() & 0x100) {
            falls();
            if (isWeak) {
                animation = 38;
                smokes();
            } else {
                animation = 39;
                burns(20, 2);
                next(35);
                write<u16>(at(0x175c), 2000);
                isHurt = true;
            }
        } else {
            if (isWeak) {
                animation = kind == 21 ? 70 : kind == 31 ? 81 : 10;
                smokes();
            } else if (kind == 21) {
                animation = 78;
                next(90);
                burns(86, (read<u16>(at(0x139a)) || read<u16>(at(0x13a0)) ? 3 : 0) + isFull);
                isHurt = true;
            } else if (has(8)) {
                animation = 11;
                next(-1);
                burns(50, 0x80152ad0, 50);
            } else if (kind == 4) {
                animation = 88;
                next(86);
                burns(66, 0x80159700, 0x801fa2c0);
            } else {
                animation = 11;
                next(isFull ? 13 : 12);
                burns(66, isFull);
                isHurt = true;
            }
            stays();
        }
        if (isHurt) {
            hurts(amount);
            const bool dies = health() <= 0;
            if (kind == 21) {
                if (dies) next(library::rand() & 2 ? 79 : 83);
            } else if (kind == 31) {
                if (dies) {
                    animation = 83;
                    lasts(30);
                    falls();
                } else {
                    animation = isFull ? 82 : 81;
                    lasts(isFull ? 86 : 66);
                }
            } else if (dies) {
                if (animation == 39) {
                    fadeColours(actor.base, 0, 0, a3);
                } else {
                    next(library::rand() % 2 + 14);
                }
            }
        }
        start(animation, kind == 21 && animation != 38 ? 100 : 50);
        if (kind == 9) return 1;
        if (health() > 0) {
            if (!(library::rand() & 1) || s16(before) != 12) cries(2);
        } else {
            cries(kind >= 16 && kind <= 18 ? 8 : 3);
        }
        return 1;
    }

    s32 run(s16 amount) {
        switch (actor.kind()) {
            case 6: return kind6(amount);
            case 33: return kind33();
            default: return any(amount);
        }
    }
};

s32 reactToFire(u32 actor, u32, s16 amount, u32 leftover) { return Fire<400>{{{actor}}, leftover}.run(amount); }

// Full strength is less.
s32 reactToFireBroken(u32 actor, u32, s16 amount, u32 leftover) { return Fire<300>{{{actor}}, leftover}.run(amount); }

}  // namespace

PORT(0x80140fe4, reactToFire, reactToFireBroken)
