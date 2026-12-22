#include "ported.h"
#include "registry.h"

// 80149254  s32 lookAhead(const Actor* actor, s16 direction, s32 length)
//
// Asks keepOut (801211a8h) what is between an actor and the place that far away from it. Returns 0 when nothing is. Otherwise it is the sum of the squares of the coordinates of the place keepOut has corrected it to: not of the distance to there, which is likely what was meant.
// And the place it starts from has the actor's x for both coordinates. So what comes out has little to do with a distance unless the actor is at x = z = 0.
//
// Side effects: keepOut's.

using namespace game;

namespace {

template <u32 z>
s32 look(u32 actor, s16 direction, s32 length) {
    const Ptr<s32> position = Actor{actor}.position();
    const Stack stack(8);
    const Ptr<s32> toX{stack.address()}, toZ{stack.address() + 4};
    *toX = (length * library::rsin(direction) + position[0]) >> 12;
    *toZ = (length * library::rcos(direction) + position[2]) >> 12;
    if (!keepOut(position[0] >> 12, position[z] >> 12, toX, toZ)) return 0;
    return *toX * *toX + *toZ * *toZ;
}

s32 lookAhead(u32 actor, s16 direction, s32 length) { return look<0>(actor, direction, length); }

// Starts from where the actor is.
s32 lookAheadBroken(u32 actor, s16 direction, s32 length) { return look<2>(actor, direction, length); }

}  // namespace

PORT(0x80149254, lookAhead, lookAheadBroken)
