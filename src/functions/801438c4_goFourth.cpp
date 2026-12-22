#include "ported.h"
#include "registry.h"

// 801438c4  s32 goFourth(Actor* actor)
//
// Has an actor go, in the fourth of its ways. The number is one of four halfwords an actor has at 801b24f8h + 8 * its number, the first for standing and the others for ways to go: resetNumbers (8012e3a8h) sets them to 68, 71, 74 and 77. This is the 77, and where it still is that, the halfword at +182ch is added, or 1 for the player's kind, 0, when the
// halfword at +668h of the scene is 1, which is when the gauge of the use of power is full, its health is under 100 and the halfword at 801afda4h isn't zero.
// When it isn't the animation there is already, bit 14 left out of the comparison, it starts with setNextAnimation (8012d520h), at the usual speed, and bit 6 of the flags set, which has the pose go over from the one before.
// When it is, nothing happens and the result is 0, unless bit 1 of the flags says the animation has ended: then it starts again, with bit 2 of the flags instead, and bit 1 of the halfword at +70h is set.
// Bit 8 of the flags, which has the animation move the actor, is set in any case, and the most it turns in a frame, +181ah, is 32.
// When it started one the state becomes 1 and so does the result.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 weak>
s32 go(u32 base) {
    const Actor actor{base};
    u16 number = read<u16>(0x801b24f8 + s16(actor.number()) * 8 + 6);
    if (number == 77) {
        const bool limps = read<u16>(0x801afda4) && actor.kind() == 0 && read<u16>(c_scene.address() + 0x668) == 1 && read<s16>(base + 0x1824) < weak;
        number += limps ? 1 : read<u16>(base + 0x182c);
    }
    if (!goWith(base, number, 32)) return 0;
    actor.state() = 1;
    return 1;
}

}  // namespace

s32 game::goFourth(u32 actor) { return go<100>(actor); }

namespace {

// Under 101.
s32 goFourthBroken(u32 actor) { return go<101>(actor); }

}  // namespace

PORT(0x801438c4, goFourth, goFourthBroken)
