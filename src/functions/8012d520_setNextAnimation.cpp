#include "ported.h"
#include "registry.h"

// 8012d520  s32 setNextAnimation(Actor* actor, s16 number)
//
// setAnimation (8012d2b4h), but bit 8 of the flags stays as it is. Everything else is written out the same way a second time.
//
// Side effects: those.

using namespace game;

namespace {

s32 setNextAnimation(u32 actor, u32 number) { return changeAnimation(actor, number, false, true); }

// Clears it.
s32 setNextAnimationBroken(u32 actor, u32 number) { return changeAnimation(actor, number, true, true); }

}  // namespace

PORT(0x8012d520, setNextAnimation, setNextAnimationBroken)
