#include "ported.h"
#include "registry.h"

// 80141d7c  s32 reactToPower(Actor* actor, unused, s16 amount, u32 leftover)
//
// What being hit does to an actor, one of the functions for it: this one always knocks it down. With bit 6 of the word at +1870h set nothing, and the result is 0; else 1.
// First hurtAndTurn (801434f4h) with the amount and -1. Then the state becomes 14, and an animation starts with setAnimation (8012d2b4h), for as many frames as go to +175ch, and with something to be seen, a task or more of those startCounted counts, and a sound of the
// bank the word at 801bfa08h points at. By the actor's kind:
//   13, 14   78 or 79, by the lowest bit of rand, at speed 50, 16 frames; the function 80155524h with 5 and the actor; sound 7
//   9        83 at speed 100, 60 frames; the same function and sound
//   31       76 at 100, 16; 8014da7ch with the number of the actor, bits 2 and 4 set, and its +3ech, and 8014b324h with 5 and its +400h; sound 5
//   others   6 to 9, by rand, at 100, 16; the same two, and 8014bae0h with the number of the actor and its +400h; sound 5. And for all but kind 33 a cry with playNoteAt (80130cfch), at the place of the actor, from the second bank of those the word at +183ch points
//            at: tone 0, key 60, volume 100, program 2, or 3 for one with no health left
//
// Side effects: those.

using namespace game;

namespace {

template <s32 cries>
s32 reactAs(u32 base, s16 amount, u32 leftover) {
    const Actor actor{base};
    if (read<u32>(base + 0x1870) & 0x40) return 0;
    hurtAndTurn(Ptr<Actor>(base), amount, -1, leftover);
    const s16 kind = actor.kind(), number = actor.number();
    const auto fall = [&](s16 animation, u16 frames, u16 speed) {
        actor.state() = 14;
        write<u16>(base + 0x175c, frames);
        write<u16>(base + 0x74, speed);
        giveAnimation(base, animation);
    };
    const auto sound = [](s16 which) { playBank(Ptr<Bank>(read<u32>(0x801bfa08)), 0, which, -1); };
    if (kind == 13 || kind == 14 || kind == 9) {
        if (kind == 9) {
            fall(83, 60, 100);
        } else {
            fall(library::rand() & 1 ? 78 : 79, 16, 50);
        }
        startCounted(0x80155524, 5, base);
        sound(7);
        return 1;
    }
    fall(kind == 31 ? 76 : library::rand() % 4 + 6, 16, 100);
    startCounted(0x8014da7c, number | 0x14, base + 0x3ec);
    startCounted(0x8014b324, 5, base + 0x400);
    if (kind != 31) startCounted(0x8014bae0, number, base + 0x400);
    sound(5);
    if (kind != 31 && kind != 33) {
        playNoteAt(Ptr<Bank>(read<u32>(base + 0x183c) + 28), 0, read<s16>(base + 0x1824) > 0 ? cries : 3, 60, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, 100);
    }
    return 1;
}

}  // namespace

s32 game::reactToPower(u32 actor, u32, s16 amount, u32 leftover) { return reactAs<2>(actor, amount, leftover); }

namespace {

// Always cries as if it was the last time.
s32 reactToPowerBroken(u32 actor, u32, s16 amount, u32 leftover) { return reactAs<3>(actor, amount, leftover); }

}  // namespace

PORT(0x80141d7c, reactToPower, reactToPowerBroken)
