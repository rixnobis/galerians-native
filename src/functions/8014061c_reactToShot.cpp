#include "ported.h"
#include "registry.h"

// 8014061c  s32 reactToShot(Actor* actor, unused, s16 amount, u32 leftover)
//
// What being hit does to an actor, one of the functions for it: by its name here one that comes from afar, since the charge of what hit it, at +175ah, counts, and at each full step, a multiple of 200, 0 as well, it is worse. First hurtAndTurn (801434f4h) with the amount and -1.
// Then an animation, started with setAnimation (8012d2b4h) at speed 100, and a state: 12 for one that stays on its feet, or 14. Two hits in a row, in state 12 already, change bit 0 of the flags, the mirrored pose, where "mirrored" is said. "Falls" also has the library's 80184d00h start the function 80149b5ch in the last free slot, with 6.
// "Weak" is at most a fifth of the full health, +1822h. How long it lasts, in frames, goes to +175ch where it is given. By the kind of the actor:
//   4            89, 30 frames, state 12, mirrored; without health 27 or 28, by rand, state 14, falls
//   6            the same with 83 for the second, not mirrored, and the height, the word at +17cch, becomes zero
//   9, 13, 14    nothing, and the result is 0, unless the byte at +1758h is 0, it isn't 9, and the charge is a full step: 76, 60 frames, or for a weak one 77, 120, speed 50, state 12
//   19           84, 60, state 14, falls: without health, or with half of it at most, by rand half the time, when the state is 12, or when bit 6 of the halfword at +62h of the animation's frame is set, or when the charge is a full step and the halfword at +178ah isn't zero.
//                Otherwise 88, 60, state 12, for a full step or in state 12, and 87, 30, state 12 for the rest
//   21           76, 60, state 14, falls, for the first three of those; otherwise state 12 with 75, 50, for a full step with +178ah, or no full step but state 12, and 70, 30 for the rest.
//                And when it has at most 60 percent of its health, the halfword at +139ah goes from 0 to 1, and with that bit 6 and at most 40 percent the one at +13a0h
//   31           mirrored; 78, 30, state 12; for a weak one or a full step 79, 30, or without health 80, state 14, falls
//   others       by a hit of kind 9 35, state 17. A full step or a weak one: without health 27 or 28, state 14, falls; else, when +178ah is zero, 34, 30, state 12, or 40 or 41 when 801405a4h, which isn't ported, says one of actors 1 and 2 has that one already; else 1, 30, state 12, with
//                bit 4 of the word at +1870h, and 26, state 14, without, or 38 when bit 8 of the frame's halfword is set. Any other hit: 38, state 14, with that bit 8, or else 0 or 1, by rand, 30, state 12, mirrored
// For all of them something to be seen, a task with the function 8014a5d0h, if there is room (startCounted), with the actor's +3ech, and 5 when the charge of the player, +1830h, is what timesTwoHundred (80146200h) gives, or else the halfword at 80192ff0h.
// And a cry, not for kinds 9, 13, 14 and 33, and in state 12 before only a third of the time as long as there is health: playNoteAt (80130cfch) where the actor is, from the second bank of those the word at +183ch points at, tone 0, key 60, volume 100, program 2, or 3 without health.
// Returns 1 but for the case above.
// What 80184d00h gets as its last argument isn't given: it is what is in $a3.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 strong>
struct Shot {
    Actor actor;
    u32 a3;
    bool wasUp = false;

    u32 at(u32 offset) const { return actor.base + offset; }
    s32 health() const { return read<s16>(at(0x1824)); }
    s32 full() const { return read<s16>(at(0x1822)); }
    bool isWeak() const { return full() / 5 >= health(); }
    bool isFullStep() const { return read<s16>(at(0x175a)) % strong == 0; }
    bool marked(u16 bit) const { return (*actor.frame()).flags() & bit; }
    void lasts(u16 frames) const { write<u16>(at(0x175c), frames); }
    void mirrored() const {
        if (wasUp) actor.flags() = actor.flags() ^ 1;
    }
    void falls() {
        library::callInTask(0x80149b5c, -1, 6, a3);
        a3 = leftoverA3();
        actor.state() = 14;
    }
    void start(s16 animation, u16 speed = 100) const {
        write<u16>(at(0x74), speed);
        giveAnimation(actor.base, animation);
    }

    s16 stays(s16 animation, u16 frames) const {
        lasts(frames);
        actor.state() = 12;
        return animation;
    }

    s16 dies() {
        const s16 animation = randKeeping(a3) % 2 + 27;
        falls();
        return animation;
    }

    // Kinds 19 and 21: whether it goes down before anything else is looked at.
    bool gives() {
        if (health() <= 0) return true;
        if (full() / 2 >= health() && randKeeping(a3) % 100 < 50 && wasUp) return true;
        return marked(0x40);
    }

    s16 kind19() {
        const bool step = isFullStep();
        if (gives() || (step && read<u16>(at(0x178a)))) {
            falls();
            lasts(60);
            return 84;
        }
        return step || wasUp ? stays(88, 60) : stays(87, 30);
    }

    s16 kind21() {
        s16 animation = 76;
        if (gives()) {
            falls();
            lasts(60);
        } else {
            const bool more = isFullStep() ? read<u16>(at(0x178a)) != 0 : wasUp;
            animation = more ? stays(75, 50) : stays(70, 30);
        }
        Ref<u16> first{at(0x139a)}, second{at(0x13a0)};
        if (full() * 60 / 100 >= health() && !first) first = 1;
        if (marked(0x40) && full() * 40 / 100 >= health() && !second) second = 1;
        return animation;
    }

    s16 kind31() {
        mirrored();
        s16 animation = stays(78, 30);
        if (isWeak() || isFullStep()) {
            animation = 79;
            if (health() <= 0) {
                animation = 80;
                falls();
            }
        }
        return animation;
    }

    s16 any() {
        if (read<u8>(at(0x1758)) == 9) {
            actor.state() = 17;
            return 35;
        }
        if (!isWeak() && !isFullStep()) {
            if (marked(0x100)) {
                actor.state() = 14;
                return 38;
            }
            mirrored();
            return stays(library::rand() & 2 ? 0 : 1, 30);
        }
        if (health() <= 0) return dies();
        if (!read<u16>(at(0x178a))) {
            const bool taken = call<s16>(0x801405a4, actor.base, 34);
            return stays(taken ? library::rand() % 2 + 40 : 34, 30);
        }
        if (read<u32>(at(0x1870)) & 0x10) return stays(1, 30);
        actor.state() = 14;
        return marked(0x100) ? 38 : 26;
    }

    s32 run(s16 amount) {
        const u16 before = actor.state();
        hurtAndTurn(Ptr<Actor>(actor.base), amount, -1, a3);
        wasUp = actor.state() == 12;
        const s16 kind = actor.kind();
        const bool isFirm = kind == 9 || kind == 13 || kind == 14;
        s32 result = 1;
        if (isFirm) {
            if (read<u8>(at(0x1758)) || kind == 9 || !isFullStep()) {
                result = 0;
            } else {
                start(isWeak() ? stays(77, 120) : stays(76, 60), 50);
            }
        } else if (kind == 4) {
            if (health() > 0) mirrored();
            start(health() > 0 ? stays(89, 30) : dies());
        } else if (kind == 6) {
            const bool lives = health() > 0;
            if (!lives) falls();
            write<u32>(at(0x17cc), 0);
            start(lives ? stays(89, 30) : 83);
        } else {
            start(kind == 19 ? kind19() : kind == 21 ? kind21() : kind == 31 ? kind31() : any());
        }

        const bool isMost = read<s16>(0x801c2fa8) == timesTwoHundred();
        startCounted(0x8014a5d0, isMost ? 5 : read<s16>(0x80192ff0), at(0x3ec));
        if (isFirm || kind == 33) return result;
        if (health() > 0 && library::rand() % 3 && before == 12) return result;
        playNoteAt(Ptr<Bank>(read<u32>(at(0x183c)) + 28), 0, health() > 0 ? 2 : 3, 60, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, 100);
        return result;
    }
};

}  // namespace

s32 game::reactToShot(u32 actor, u32, s16 amount, u32 leftover) { return Shot<200>{{actor}, leftover}.run(amount); }

namespace {

// Takes half a step for one.
s32 reactToShotBroken(u32 actor, u32, s16 amount, u32 leftover) { return Shot<100>{{actor}, leftover}.run(amount); }

}  // namespace

PORT(0x8014061c, reactToShot, reactToShotBroken)
