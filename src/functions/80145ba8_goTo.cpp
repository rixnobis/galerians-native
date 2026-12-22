#include "ported.h"
#include "registry.h"

// 80145ba8  s32 goTo(Actor* actor, s32 x, s32 z, s32 angle, s16 fast)
//
// A step of having an actor walk to a place. It is there when it isn't more than 40 from it for x and z, each by itself, with the words at +17c8h and +17d0h shifted down by 12 and cut to 16 bits. Then it stands (80143c94h) and turns to the angle, with startTurn (80145b5ch), and the result is 1 as soon as there is nothing to turn; with a negative angle it is 1 at once, and it doesn't stand.
// Otherwise measureTurn (80145ae8h) gets the direction the place is in, by ratan2 of the two distances in 4096ths, which stay behind where the word at 801eb548h points, and it goes with goFourth (801438c4h) or, when the last argument is zero, goSecond (80143a44h). The result is 0.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 near>
s32 go(u32 actor, s32 x, s32 z, s32 angle, s16 fast) {
    const s32 atX = read<s32>(actor + 0x17c8), atZ = read<s32>(actor + 0x17d0);
    const auto isNear = [](s16 at, s32 goal) { return at >= goal - near && at <= goal - near + near * 2; };
    if (isNear(atX >> 12, x) && isNear(atZ >> 12, z)) {
        if (angle < 0) return 1;
        stand(actor);
        return startTurn(actor, angle) != 0;
    }
    const Ptr<s32> difference{read<u32>(0x801eb548)};
    difference[0] = (x << 12) - atX;
    difference[2] = (z << 12) - atZ;
    measureTurn(actor, library::ratan2((x << 12) - atX, (z << 12) - atZ) & 0xfff);
    if (fast) {
        goFourth(actor);
    } else {
        goSecond(actor);
    }
    return 0;
}

s32 goTo(u32 actor, s32 x, s32 z, s32 angle, s16 fast) { return go<40>(actor, x, z, angle, fast); }

// Stops further away.
s32 goToBroken(u32 actor, s32 x, s32 z, s32 angle, s16 fast) { return go<60>(actor, x, z, angle, fast); }

}  // namespace

PORT(0x80145ba8, goTo, goToBroken)
