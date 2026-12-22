#include "ported.h"
#include "registry.h"

// 801418d0  s16 burnOn(Actor* actor, unused, unused, u32 leftover)
//
// Which animation comes next for an actor on fire: returns the halfword at +1788h, with a sign, that reactToFire (80140fe4h) chose. By what it is, how much longer the actor burns, added to the halfword at +1786h, and its state change:
//   kind 21, by the halfword at +4:
//     79     63 more, state 14, fades
//     83     88 more, state 14, fades
//     90     24 more, state 12
//   all others:
//     -1     burns for 42 from now, state 12, and the animation is 86
//     12     40 more, state 12
//     13     120 more, state 12
//     14     150 more, state 14, fades
//     15     130 more, state 14, fades
//     35     40 more, state 14, and fades when it has no health left
// Anything else changes nothing. "Fades" is fadeColours (80144fcch), which passes on what is in $a3.
//
// Side effects: those.

using namespace game;

namespace {

template <u16 longest>
s16 burn(u32 base, u32 leftover) {
    const Actor actor{base};
    const s16 animation = read<s16>(base + 0x1788);
    const auto more = [&](u16 frames, u16 state, bool fades) {
        if (fades) fadeColours(base, 0, 0, leftover);
        write<u16>(base + 0x1786, read<u16>(base + 0x1786) + frames);
        actor.state() = state;
    };
    if (actor.kind() == 21) {
        if (animation == 79) more(63, 14, true);
        if (animation == 83) more(88, 14, true);
        if (animation == 90) more(24, 12, false);
        return animation;
    }
    switch (animation) {
        case -1:
            write<u16>(base + 0x1786, 2);
            more(40, 12, false);
            return 86;
        case 12: more(40, 12, false); break;
        case 13: more(120, 12, false); break;
        case 14: more(longest, 14, true); break;
        case 15: more(130, 14, true); break;
        case 35: more(40, 14, read<s16>(base + 0x1824) <= 0); break;
    }
    return animation;
}

s16 burnOn(u32 actor, u32, u32, u32 leftover) { return burn<150>(actor, leftover); }

s16 burnOnBroken(u32 actor, u32, u32, u32 leftover) { return burn<149>(actor, leftover); }

}  // namespace

PORT(0x801418d0, burnOn, burnOnBroken)
