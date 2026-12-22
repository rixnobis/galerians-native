#include "ported.h"
#include "registry.h"

// 8013e81c  s32 wayAlong(Actor* actor, s32 distance)
//
// Which way an actor has to go to get past what is in front of it. Looks at the place that is the distance ahead of it, by its heading, the halfword at +1814h, with rsin and rcos, from the place in the words at +17c8h and +17d0h, in 4096ths, rounded toward zero. keepOut (801211a8h) moves it out of what is there.
// Returns 0 when it says that nothing is, the opposite of the heading when it says 2, and else the direction, by ratan2, from where the actor is, there rounded down, to where the place was moved to. That difference is also left in the vector the word at 801eb548h points at, at +0 and +8. A direction is 0 to 4095.
//
// Side effects: that.

using namespace game;

namespace {

template <u32 half>
s32 along(u32 base, s32 distance) {
    const Actor actor{base};
    const Ptr<s32> from = actor.position();
    const Stack stack(8);
    const Ptr<s32> x(stack.address()), z = x + 1;
    x[0] = (library::rsin(s16(actor.heading())) * distance + from[0]) / 4096;
    z[0] = (library::rcos(s16(actor.heading())) * distance + from[2]) / 4096;
    const s16 found = keepOut(from[0] >> 12, from[2] >> 12, x, z);
    if (!found) return 0;
    if (found == 2) return (actor.heading() + half) & 0xfff;
    const Ptr<s32> difference{read<u32>(0x801eb548)};
    difference[0] = x[0] - (from[0] >> 12);
    difference[2] = z[0] - (from[2] >> 12);
    return library::ratan2(difference[0], difference[2]) & 0xfff;
}

s32 wayAlong(u32 actor, s32 distance) { return along<2048>(actor, distance); }

// Goes on instead of back.
s32 wayAlongBroken(u32 actor, s32 distance) { return along<0>(actor, distance); }

}  // namespace

PORT(0x8013e81c, wayAlong, wayAlongBroken)
