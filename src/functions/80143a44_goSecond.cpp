#include "ported.h"
#include "registry.h"

// 80143a44  s32 goSecond(Actor* actor)
//
// Has an actor go, in the second of its four ways. The number is one of four halfwords an actor has at 801b24f8h + 8 * its number, the first for standing and the others for ways to go: resetNumbers (8012e3a8h) sets them to 68, 71, 74 and 77. This is the 71, and where it still is that, the halfword at +182ch is added.
// When it isn't the animation there is already, bit 14 left out of the comparison, it starts with setNextAnimation (8012d520h), at the usual speed, and bit 6 of the flags set, which has the pose go over from the one before.
// When it is, nothing happens and the result is 0, unless bit 1 of the flags says the animation has ended: then it starts again, with bit 2 of the flags instead, and bit 1 of the halfword at +70h is set.
// Bit 8 of the flags, which has the animation move the actor, is set in any case, and the most it turns in a frame, +181ah, is 48.
// Returns 1 when it started one.
//
// goThird (80143b58h) and goFourth (801438c4h) are the same but for the number.
//
// Side effects: those.

using namespace game;

namespace {

}  // namespace

s32 game::goWith(u32 base, u16 number, u16 turn, u16 ended) {
    const Actor actor{base};
    write<u16>(base + 0x181a, turn);
    actor.flags() |= 0x100;
    const bool same = actor.animation() == (number & 0xbfff);
    if (same && !(actor.flags() & 2)) return 0;
    actor.flags() |= same ? 4 : 0x40;
    takeUsualSpeed(base);
    giveNextAnimation(base, number);
    if (same) write<u16>(base + 0x70, read<u16>(base + 0x70) | ended);
    return 1;
}

namespace {

template <u16 ended>
s32 go(u32 actor) {
    u16 number = read<u16>(0x801b24f8 + read<s16>(actor) * 8 + 2);
    if (number == 71) number += read<u16>(actor + 0x182c);
    return goWith(actor, number, 48, ended);
}

}  // namespace

s32 game::goSecond(u32 actor) { return go<2>(actor); }

namespace {

// Doesn't say that it started again.
s32 goSecondBroken(u32 actor) { return go<0>(actor); }

}  // namespace

PORT(0x80143a44, goSecond, goSecondBroken)
