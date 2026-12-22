#include "ported.h"
#include "registry.h"

// 80145a50  s32 turnMarked(Actor* actor, s16 angle)
//
// Sets bit 18 of the actor's flags, and returns what startTurn (80145b5ch) does for the angle.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 bit>
s32 turn(u32 actor, s16 angle) {
    write<u32>(actor + 0x1858, read<u32>(actor + 0x1858) | bit);
    return startTurn(actor, angle);
}

s32 turnMarked(u32 actor, s16 angle) { return turn<0x40000>(actor, angle); }

// Another bit.
s32 turnMarkedBroken(u32 actor, s16 angle) { return turn<0x80000>(actor, angle); }

}  // namespace

PORT(0x80145a50, turnMarked, turnMarkedBroken)
