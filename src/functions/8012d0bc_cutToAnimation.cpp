#include "ported.h"
#include "registry.h"

// 8012d0bc  s32 cutToAnimation(Actor* actor, s16 number)
//
// setAnimation (8012d2b4h), but the pose never goes over from the one before, whatever bit 6 of the flags says: it is stopBlend (8012cfa4h) in any case.
//
// Side effects: those.

using namespace game;

namespace {

s32 cutToAnimation(u32 actor, u32 number) { return changeAnimation(actor, number, true, false); }

// Lets the bit decide.
s32 cutToAnimationBroken(u32 actor, u32 number) { return changeAnimation(actor, number, true, true); }

}  // namespace

PORT(0x8012d0bc, cutToAnimation, cutToAnimationBroken)
