#include "ported.h"
#include "registry.h"

// 80140274  s16 inSteps(const Actor* actor)
//
// The signed halfword at +175ah of an actor, the charge of what hit it, divided by 200 toward zero, and 1 more.
//
// Side effects: none.
//
// No session has called it.

using namespace game;

namespace {

template <s32 step>
s16 steps(u32 actor) { return read<s16>(actor + 0x175a) / step + 1; }

s16 inSteps(u32 actor) { return steps<200>(actor); }

// Longer steps.
s16 inStepsBroken(u32 actor) { return steps<201>(actor); }

}  // namespace

PORT(0x80140274, inSteps, inStepsBroken)
