#include "ported.h"
#include "registry.h"

// 80157468  s32 turnToPlayer(u16* heading, s16 slowness, s16 most, const s16* place)
//
// Turns something that flies toward the player, whose place is the three words at +218h of him. The distances for x and z, from the halfwords at +0 and +4 of the place, go where the word at 801eb548h points, at +0 and +8, and the angle ratan2 makes of them is where he is.
// The heading gets what is missing to it, by wrapAngle (8012cf4ch), divided by the second argument, when that is less than the third and not zero. Only to one side, so: any negative one is less, and is turned by however large it is. With 0 for the second argument it doesn't turn.
// Returns the square of the distance, without the height.
//
// Side effects: those.

using namespace game;

namespace {

template <bool bothSides>
s32 turn(Ptr<u16> heading, s16 slowness, s16 most, Ptr<s16> place) {
    const u32 player = c_actors.address();
    const Ptr<s32> difference{read<u32>(0x801eb548)};
    difference[0] = read<s32>(player + 0x218) - place[0];
    difference[2] = read<s32>(player + 0x220) - place[2];
    const s16 angle = library::ratan2(difference[0], difference[2]);
    if (slowness) {
        const s16 missing = wrapAngle(angle - s16(*heading));
        if (missing < most && missing && (!bothSides || missing > -most)) *heading = *heading + missing / slowness;
    }
    return difference[0] * difference[0] + difference[2] * difference[2];
}

}  // namespace

s32 game::turnToPlayer(Ptr<u16> heading, s16 slowness, s16 most, Ptr<s16> place) { return turn<false>(heading, slowness, most, place); }

namespace {

// The limit for both sides.
s32 turnToPlayerBroken(Ptr<u16> heading, s16 slowness, s16 most, Ptr<s16> place) { return turn<true>(heading, slowness, most, place); }

}  // namespace

PORT(0x80157468, turnToPlayer, turnToPlayerBroken)
