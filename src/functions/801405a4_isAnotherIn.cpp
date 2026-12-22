#include "ported.h"
#include "registry.h"

// 801405a4  s32 isAnotherIn(const Actor* actor, s16 animation)
//
// Whether another one of the actors 1 and 2 is in that animation, the halfword at +72h: one that exists, its kind not -1, and isn't dead, state 24. Returns 1 or 0. Actor 3 isn't looked at.
//
// Side effects: none.
//
// No session has called it.

using namespace game;

namespace {

template <s32 end>
s32 another(u32 self, s16 animation) {
    for (s32 i = 1; i < end; i++) {
        const Actor actor = c_actors[i];
        if (actor.base == self || actor.state() == 24 || actor.kind() == -1) continue;
        if (s16(actor.animation()) == animation) return 1;
    }
    return 0;
}

s32 isAnotherIn(u32 actor, s16 animation) { return another<3>(actor, animation); }

// Looks at the last one, too.
s32 isAnotherInBroken(u32 actor, s16 animation) { return another<4>(actor, animation); }

}  // namespace

PORT(0x801405a4, isAnotherIn, isAnotherInBroken)
