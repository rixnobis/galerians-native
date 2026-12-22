#include "ported.h"
#include "registry.h"

// 8014379c  s32 pickHeld(const Actor* actor)
//
// Which of two animations an actor goes on with that is held in the air, by stagger (8013f230h): 17 or 18. It is the one the first of the other two actors, 1 and 2, isn't in that is in one of them, and any, by rand, when neither is.
// Returns the number.
//
// Side effects: none but rand's.

using namespace game;

namespace {

template <s32 odd>
s32 pickFor(u32 actor) {
    for (s32 i = 1; i < 3; i++) {
        const Ptr<Actor> other = c_actors + i;
        if (other.address() == actor) continue;
        const s16 animation = (*other).animation();
        if (animation == 17) return 18;
        if (animation == 18) return 17;
    }
    return library::rand() % 2 == odd ? 18 : 17;
}

s32 pickHeld(u32 actor) { return pickFor<1>(actor); }

// The other one by rand.
s32 pickHeldBroken(u32 actor) { return pickFor<0>(actor); }

}  // namespace

PORT(0x8014379c, pickHeld, pickHeldBroken)
