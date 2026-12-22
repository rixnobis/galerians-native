#include "ported.h"
#include "registry.h"

// 8013b274  void clearActors()
//
// Makes all four actors ones that aren't there: number each at +0, and -1 in the five halfwords from +2 on, the kind at +4 being one. The halfword at +13ach becomes 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void clear() {
    for (s32 i = 0; i < 4; i++) {
        const Ptr<u16> actor{(c_actors + i).address()};
        actor[0] = i;
        for (s32 k = 1; k <= count; k++) actor[k] = 0xffff;
        write<u16>(actor.address() + 0x13ac, 0);
    }
}

}  // namespace

void game::clearActors() { clear<5>(); }

namespace {

void clearActorsBroken() { clear<4>(); }

}  // namespace

PORT(0x8013b274, clearActors, clearActorsBroken)
