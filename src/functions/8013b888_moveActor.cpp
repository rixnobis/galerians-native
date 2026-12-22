#include "ported.h"
#include "registry.h"

// 8013b888  void moveActor(unused, Actor* actor)
//
// What happens to an actor in a frame besides what it decides itself: its animation, its steps, where it goes, and drawing it. In this order:
//   1. animate (8012d774h).
//   2. Two footsteps, for bits 0 and 1 of the halfword at +62h of the animation's frame. Neither with bit 15, 17 or 21 of the actor's flags or for kind 38. The halfword at +1854h changes between 0 and 1 and picks one of two notes, whose addresses are
//      at +1844h, for 1, and +1848h, for the first bit, and at +184ch and +1850h for the second: tone, program and key, a byte each, and the volume in the halfword at +4. Kinds 0, 1 and 36 play it with playNote (8012fe14h) from the bank the word at 801bfa2ch points at,
//      equally loud on both sides, and the others with playNoteAt (80130cfch) from their own, +1834h, where they are.
//   3. What is left of a turn, +1818h, goes to the heading, +1814h: at most +181ah of it, the way it points.
//   4. The angles of part 0, three halfwords from +148h on, go to the words from +17d4h on, and what was there to +17e0h on. With bit 9 of the flags only the second goes, and nothing is kept.
//   5. Actors keep 240 apart. For each of actors 1 to 3 but itself, never the player, the push at +17ech gets the direction this one has it in, at +1792h + 8 * n, times what the distance, the root of the word at +1794h + 8 * n, is under that: a negative amount, so away from it.
//      Not when either is in state 24 or has bit 15 or 25 of the flags set, when this one is in state 20 or 21, or when there is no other, kind -1. For the player, its own bit 25 isn't looked at.
// Without bit 17 of the flags:
//   6. Two shoves to the side, how strong is at +1804h and at +1808h, are added to the push: a quarter turn above the heading and a quarter turn below. Each goes down by half the word at 801c1760h or 801c1764h, to zero at the least.
//   7. stopAtWalls (8013d4a4h), unless bit 19 is set or the state is 16.
//   8. The motion at +17f8h and the push, this one without y, are added to the place at +17c8h.
// And as long as the halfword at 80191324h is zero, looked at each time: layOutActor (8013c960h), and, without bit 15 of the flags and when isInTrigger (8013d8dch) says no, showActor (8013d410h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void footstep(const Actor& actor, u16 mark, u32 notes) {
    if (!((*actor.frame()).flags() & mark) || actor.flags() & 0x228000 || actor.kind() == 38) return;
    Ref<u16> foot{actor.base + 0x1854};
    foot = foot ^ 1;
    const u32 note = read<u32>(actor.base + notes + (foot ? 0 : 4));
    const u8 tone = read<u8>(note), program = read<u8>(note + 1), key = read<u8>(note + 2);
    const s16 volume = read<s16>(note + 4), kind = actor.kind();
    if (kind == 0 || kind == 1 || kind == 36) {
        playNote(Ptr<Bank>(read<u32>(0x801bfa2c)), tone, program, key, volume, volume, -1);
    } else {
        playNoteAt(Ptr<Bank>(read<u32>(actor.base + 0x1834)), tone, program, key, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, volume);
    }
}

void turn(const Actor& actor) {
    Ref<s16> left{actor.base + 0x1818}, most{actor.base + 0x181a};
    if (!left) return;
    const s16 whole = divide(left, most);
    const s32 step = whole ? (left > 0 ? most : -most) : left % most;
    actor.heading() = actor.heading() + step;
    left = left - step;
}

template <s32 apart>
void keepApart(const Actor& actor) {
    const bool isPlayer = actor.base == c_actors.address();
    for (s32 i = 1; i < 4; i++) {
        const Actor other = c_actors[i];
        if (other.base == actor.base) continue;
        const u16 state = actor.state();
        if (state == 24 || other.state() == 24 || state == 20 || state == 21) continue;
        if (!isPlayer && actor.flags() & 0x2000000) continue;
        if (other.flags() & 0x2000000 || (actor.flags() | other.flags()) & 0x8000 || other.kind() == -1) continue;
        const s32 over = library::squareRoot0(read<s32>(actor.base + 0x1794 + i * 8)) - apart;
        if (over >= 0) continue;
        actor.push()[0] += s32(u32(over) * library::rsin(actor.bearing(i)));
        actor.push()[2] += s32(u32(over) * library::rcos(actor.bearing(i)));
    }
}

void shove(const Actor& actor, u32 offset, s32 side, u32 loss) {
    Ref<s32> strength{actor.base + offset};
    if (!strength) return;
    const s32 direction = (s16(actor.heading()) + side) & 0xfff;
    actor.push()[0] += s32(u32(s32(strength)) * library::rsin(direction)) / 4096;
    actor.push()[2] += s32(u32(s32(strength)) * library::rcos(direction)) / 4096;
    const s32 left = strength - read<s32>(loss) / 2;
    strength = left < 0 ? 0 : left;
}

template <s32 apart>
void move(u32 base) {
    const Actor actor{base};
    animate(Ptr<Actor>(base));
    footstep(actor, 1, 0x1844);
    footstep(actor, 2, 0x184c);
    turn(actor);

    const Ptr<s32> now{base + 0x17d4}, before{base + 0x17e0};
    const Ptr<s16> angles{base + 0x148};
    if (actor.flags() & 0x200) {
        now[1] = s32(angles[1]);
    } else {
        for (s32 i = 0; i < 3; i++) {
            before[i] = s32(now[i]);
            now[i] = s32(angles[i]);
        }
    }
    keepApart<apart>(actor);

    if (!(actor.flags() & 0x20000)) {
        shove(actor, 0x1804, 1024, 0x801c1760);
        shove(actor, 0x1808, -1024, 0x801c1764);
        if (!(actor.flags() & 0x80000) && actor.state() != 16) stopAtWalls(Ptr<Actor>(base));
        const Ptr<s32> position = actor.position(), motion = actor.motion(), push = actor.push();
        for (s32 i = 0; i < 3; i++) position[i] += motion[i];
        position[0] += push[0];
        position[2] += push[2];
    }
    Ref<s16> hidden{0x80191324};
    if (hidden) return;
    layOutActor(base);
    if (!hidden && !(actor.flags() & 0x8000) && !s16(isInTrigger(base))) showActor(base);
}

}  // namespace

void game::moveActor(u32, u32 actor) { move<240>(actor); }

namespace {

// Lets them come closer.
void moveActorBroken(u32, u32 actor) { move<200>(actor); }

}  // namespace

PORT(0x8013b888, moveActor, moveActorBroken)
