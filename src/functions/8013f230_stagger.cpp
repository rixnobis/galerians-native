#include "ported.h"
#include "registry.h"

// 8013f230  s32 stagger(Actor* actor, unused, unused, u32 leftover)
//
// A turn of an actor that was hit and stays on its feet, state 12.
// In one of the special animations of isInSpecialAnimation (80143764h) and hit by a hit of kind 4, by the halfword at +176eh and the byte at +1758h, it isn't asked for anything else: whenever the counter of frames at 801e2282h is a multiple of a number from 20 to 35, by rand, the function 80155524h is started with
// 8000h and the actor (startCounted), and at the last frame of the animation, bit 15 at +62h, comes another at speed 100: for kind 6 92, with the height, the word at +17cch, zero, and after animation 16 the one 8014379ch picks, which isn't ported. The result is 0.
// Otherwise takeHit (801404b4h), after a hit the result is 1, and in every other case 0:
//   In a special animation with the time over, the halfword at +175ch, and the animation as well, by bit 1 of the flags, it is 19 or for kind 6 93, at speed 100.
//   In animation 33 struggle (80140000h) shortens the time.
//   When the time is over or the animation is: kind 4 in 88 gets the one 801418d0h picks, which isn't ported, at speed 100, with bit 6 of the flags, and state 2; kind 21 in 11 and 78 the same but for the flag and the state, and all others in 11 at speed 50. With any other animation it is over: state 0, and bit 6.
// The animations start with setAnimation (8012d2b4h).
//
// Side effects: those.

using namespace game;

namespace {

template <s16 slow>
s32 staggerOn(u32 base, u32 leftover) {
    const Actor actor{base};
    const Ptr<Actor> pointer{base};
    const s16 kind = actor.kind();
    const auto change = [&](s16 speed, s16 animation) {
        write<u16>(base + 0x74, speed);
        giveAnimation(base, animation);
        return 0;
    };
    const auto picked = [&] { return call<s16>(0x801418d0, base); };
    if (isInSpecialAnimation(pointer) && actor.wasHit() && read<u8>(base + 0x1758) == 4) {
        const s32 every = (library::rand() & 15) + 20;
        if (read<u16>(0x801e2282) % every == 0) startCounted(0x80155524, 0x8000, base);
        if (!((*actor.frame()).flags() & 0x8000)) return 0;
        if (kind == 6) {
            write<u32>(base + 0x17cc, 0);
            return change(100, 92);
        }
        return actor.animation() == 16 ? change(100, call<s16>(0x8014379c, base)) : 0;
    }
    if (takeHitWith(base, base, leftover)) return 1;
    const Ref<u16> time{base + 0x175c};
    const bool ended = actor.flags() & 2;
    const s16 animation = actor.animation();
    if (isInSpecialAnimation(pointer) && !time && ended) return change(100, kind == 6 ? 93 : 19);
    if (animation == 33) struggle(pointer);
    if (time && !ended) return 0;
    if (kind == 4 && animation == 88) {
        actor.flags() |= 0x40;
        change(100, picked());
        actor.state() = 2;
        return 0;
    }
    if (kind == 21 && (animation == 11 || animation == 78)) return change(100, picked());
    if (kind != 4 && kind != 21 && animation == 11) return change(slow, picked());
    actor.state() = 0;
    actor.flags() |= 0x40;
    return 0;
}

}  // namespace

s32 game::stagger(u32 actor, u32, u32, u32 leftover) { return staggerOn<50>(actor, leftover); }

namespace {

// At the full speed.
s32 staggerBroken(u32 actor, u32, u32, u32 leftover) { return staggerOn<100>(actor, leftover); }

}  // namespace

PORT(0x8013f230, stagger, staggerBroken)
