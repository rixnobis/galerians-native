#include "ported.h"
#include "registry.h"

// 8014281c  void hurtPlayer(Actor* player, unused, s16 amount, s16 which)
//
// What being hit does to the player, by one of seventeen kinds of hit, each of which has a function of its own that calls this one. The one who hit is the actor whose number is at +1774h. In each kind hurtAndTurn (801434f4h) with the amount, then an animation with setAnimation (8012d2b4h) at speed 100,
// for as many frames as go to the halfword at +175ch. A pattern of the pad's vibration comes first (80165b18h).
//   0        pattern 2; in state 12 already it is knocked down, else it staggers
//   3        no pattern, staggers
//   10       pattern 2, staggers
//   13       like 0
//   1, 6, 7  patterns 7, 21 and 18, knocked down
//   11, 12, 16  patterns 2, 18 and 18, knocked down
//   2, 8, 9  patterns 15, 18 and 2, animation 36, 20 frames
//   4        pattern 20, the same animation, and a sound with playNoteAt (80130cfch) where the other one is, from its own bank, +1834h: tone 0, program 9, key 60, volume 64
//   14       pattern 21, animation 2 or 3, by rand, 20 frames
//   15       the same with pattern 2, 30 in the halfword at +1786h, and the function 8014d2cch with 0 and the player, by startCounted
//   others   the same without a pattern
//   5        something else altogether: state 14, animation 8 or 9, by rand, 90 frames, the library's 80184d00h starts the function 80149b5ch in the last free slot with 30, and 8014da7ch, with the number and bits 2 and 4 set and the player's +3ech, and 8014b324h, with 5 and its +400h, are started by
//            startCounted. That is all.
// Staggers: the function 80155524h with 1 and the player, by startCounted, and animation 33 for 127 frames. Knocked down: animation 26, 20 frames, state 14, and hurtAndTurn gets 1, which has it turn, and -1 everywhere else.
// But for the last kind and that one, the state becomes 12. With health left there is a cry, number 2 of the second bank at the word at 801bfa2ch, with play (8012fa98h); without it is number 3, state 14 and animation 26 in any case, and, but for kinds 3 and 4, the player turns to where the hit came
// from: the halfword at +1772h and half a turn, in its heading.
// Last, for the kinds 0, 1, 2, 5 to 8 and the ones not named, but not for 5 as said, a sound from the bank of the other one with playNoteOf (8012fc18h): the halfword at +1838h, tone 0, program 3, key 60, volume 127.
// What hurtAndTurn gets in $a3 is the number of the kind, moved up by 16 bits, or what the functions before leave there.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 stagger>
struct Hit {
    Actor player;
    s16 amount;
    u32 a3;

    void suffer(u16 frames, s16 always) const {
        write<u16>(player.base + 0x175c, frames);
        hurtAndTurn(Ptr<Actor>(player.base), amount, always, a3);
        write<u16>(player.base + 0x74, 100);
    }

    // A task takes $a3 for its argument, but only when it is started.
    void show(u32 function, s32 a, u32 b) {
        const bool hasRoom = read<s16>(0x80193250) < 6;
        startCounted(function, a, b);
        if (hasRoom) a3 = leftoverA3();
    }

    void fall() {
        const s16 animation = randKeeping(a3) % 2 + 8;
        player.state() = 14;
        library::callInTask(0x80149b5c, -1, 30, a3);
        a3 = leftoverA3();
        suffer(90, -1);
        giveAnimation(player.base, animation);
        startCounted(0x8014da7c, s16(player.number()) | 0x14, player.base + 0x3ec);
        startCounted(0x8014b324, 5, player.base + 0x400);
    }

    void run(s16 which) {
        if (which == 5) return fall();
        const Actor other = c_actors[s16(player.hitter())];
        const Ptr<Bank> bank{read<u32>(other.base + 0x1834)};
        constexpr s16 patterns[17] = {2, 7, 15, -1, 20, -1, 21, 18, 18, 2, 2, 2, 18, 2, 21, 2, 18};
        const bool isKnown = which >= 0 && which < 17;
        if (isKnown && patterns[which] >= 0) startPatternNumber(patterns[which]);
        const bool isFirst = which == 0 || which == 13;
        const bool falls = which == 1 || which == 6 || which == 7 || which == 11 || which == 12 || which == 16 || (isFirst && player.state() == 12);
        s16 animation = 36;
        u16 state = 12;
        if (falls) {
            animation = 26;
            state = 14;
            suffer(20, 1);
        } else if (isFirst || which == 3 || which == 10) {
            show(0x80155524, 1, player.base);
            animation = 33;
            suffer(stagger, -1);
        } else {
            if (which == 4) {
                playNoteAt(bank, 0, 9, 60, -1, other.position()[0] >> 12, other.position()[2] >> 12, 64);
                a3 = leftoverA3();
            } else if (which != 2 && which != 8 && which != 9) {
                if (which == 15) {
                    write<u16>(player.base + 0x1786, 30);
                    show(0x8014d2cc, 0, player.base);
                }
                animation = randKeeping(a3) % 2 + 2;
            }
            suffer(20, -1);
        }

        const Ptr<Bank> own{read<u32>(0x801bfa2c)};
        if (read<s16>(player.base + 0x1824) > 0) {
            player.state() = state;
            playBank(own, 1, 2, -1);
        } else {
            animation = 26;
            if (which != 3 && which != 4) player.heading() = (player.hitDirection() + 2048) & 0xfff;
            player.state() = 14;
            playBank(own, 1, 3, -1);
        }
        giveAnimation(player.base, animation);
        const bool hasOwnSound = isKnown && (which == 3 || which == 4 || which >= 9);
        if (!hasOwnSound) playNoteOf(bank, read<s16>(other.base + 0x1838), 0, 3, 60, 127, -1);
    }
};

}  // namespace

void game::hurtPlayer(u32 player, u32, s16 amount, s16 which) { Hit<127>{{player}, amount, u32(which) << 16}.run(which); }

namespace {

// A frame less.
void hurtPlayerBroken(u32 player, u32, s16 amount, s16 which) { Hit<126>{{player}, amount, u32(which) << 16}.run(which); }

}  // namespace

PORT(0x8014281c, hurtPlayer, hurtPlayerBroken)
