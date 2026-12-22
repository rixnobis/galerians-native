#include "ported.h"
#include "registry.h"

// 80143b58  s32 goThird(Actor* actor, s16 variant)
//
// Has an actor go, in the third of its four ways. The number is one of four halfwords an actor has at 801b24f8h + 8 * its number, the first for standing and the others for ways to go: resetNumbers (8012e3a8h) sets them to 68, 71, 74 and 77. This is the 74, and where it still is that, the second argument is added, or for 0 the halfword at +182ch.
// When it isn't the animation there is already, bit 14 left out of the comparison, it starts with setNextAnimation (8012d520h), at the usual speed, and bit 6 of the flags set, which has the pose go over from the one before.
// When it is, nothing happens and the result is 0, unless bit 1 of the flags says the animation has ended: then it starts again, with bit 2 of the flags instead, and bit 1 of the halfword at +70h is set.
// Bit 8 of the flags, which has the animation move the actor, is set in any case, and the most it turns in a frame, +181ah, is 48.
// Returns 1 when it started one.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 usual>
s32 go(u32 actor, s16 variant) {
    u16 number = read<u16>(0x801b24f8 + read<s16>(actor) * 8 + 4);
    if (number == 74) number += variant ? u16(variant) : read<u16>(actor + usual);
    return goWith(actor, number, 48);
}

}  // namespace

s32 game::goThird(u32 actor, s16 variant) { return go<0x182c>(actor, variant); }

namespace {

// Takes another halfword.
s32 goThirdBroken(u32 actor, s16 variant) { return go<0x182e>(actor, variant); }

}  // namespace

PORT(0x80143b58, goThird, goThirdBroken)
