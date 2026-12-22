#include "ported.h"
#include "registry.h"

// 80145da4  s32 playOutSlowly(Actor* actor, s16 number)
//
// Has an actor do an animation and tells when it is over; called again and again until then.
// Without the animation, bit 14 of the number left out of the comparison, it starts with setAnimation (8012d2b4h), at half the usual speed, rounded toward zero, the state becomes 36, and unless it was that already bit 6 of the flags is set, which has the pose go over from the one before. The result is 0.
// With it the result is 0 until bit 1 of the flags says it has ended, and then 1; with bit 13 of the flags it is started again at that moment, at the same speed.
// playOut (80145cf4h) is the same at the full speed.
//
// Side effects: those.

using namespace game;

namespace {

template <u16 state>
s32 play(u32 base, s16 number) {
    const Actor actor{base};
    const auto start = [&] {
        write<u16>(base + 0x74, read<s16>(read<u32>(base + 0x84) + 4) / 2);
        giveAnimation(base, number);
    };
    if (s16(actor.animation()) != s16(number & 0xbfff)) {
        if (actor.state() != state) actor.flags() |= 0x40;
        actor.state() = 36;
        start();
        return 0;
    }
    if (!(actor.flags() & 2)) return 0;
    if (actor.flags() & 0x2000) start();
    return 1;
}

}  // namespace

s32 game::playOutSlowly(u32 actor, s16 number) { return play<36>(actor, number); }

namespace {

// Always has the pose go over.
s32 playOutSlowlyBroken(u32 actor, s16 number) { return play<0xffff>(actor, number); }

}  // namespace

PORT(0x80145da4, playOutSlowly, playOutSlowlyBroken)
