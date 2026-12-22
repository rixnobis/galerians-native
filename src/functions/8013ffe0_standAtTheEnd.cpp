#include "ported.h"
#include "registry.h"

// 8013ffe0  void standAtTheEnd(Actor* actor)
//
// When the animation has ended, by bit 1 of the flags at +1858h, the state at +185ch becomes 0.
//
// Side effects: that. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 bit>
void stand(u32 base) {
    const Actor actor{base};
    if (actor.flags() & bit) actor.state() = 0;
}

void standAtTheEnd(u32 actor) { stand<2>(actor); }

// Another bit.
void standAtTheEndBroken(u32 actor) { stand<1>(actor); }

}  // namespace

PORT(0x8013ffe0, standAtTheEnd, standAtTheEndBroken)
