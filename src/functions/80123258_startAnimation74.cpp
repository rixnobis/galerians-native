#include "ported.h"
#include "registry.h"

// 80123258  s32 startAnimation74(Actor* actor)
//
// Sets the halfword at +181ah of an actor to 48 and bit 24 of its flags, and begins animation 74 with setAnimation (8012d2b4h) at its usual speed (takeUsualSpeed), unless it is in that. Returns 1 if it did, and else 0.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <s16 animation>
s32 begin(u32 base) {
    const Actor actor{base};
    write<u16>(base + 0x181a, 48);
    actor.flags() = actor.flags() | 0x1000000;
    if (s16(actor.animation()) == 74) return 0;
    takeUsualSpeed(base);
    giveAnimation(base, animation);
    return 1;
}

s32 startAnimation74(u32 actor) { return begin<74>(actor); }

// Another one.
s32 startAnimation74Broken(u32 actor) { return begin<75>(actor); }

}  // namespace

PORT(0x80123258, startAnimation74, startAnimation74Broken)
