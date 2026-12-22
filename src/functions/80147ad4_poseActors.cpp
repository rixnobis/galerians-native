#include "ported.h"
#include "registry.h"

// 80147ad4  void poseActors()
//
// Gives each of the four actors that has no animation yet, 0 at +72h, one, and a pose. Those that don't exist, kind -1, are left out.
// Which one is by the health at +1824h: 46 when that is -2, and 68, standing, for anything else, with cutToAnimation (8012d0bch). With -1, which is dead, the actor goes away, its kind becomes -1, and there is no animation.
// Then in any case animate (8012d774h), the second angle of part 0, at +14ah, to the word at +17d8h, and layOutActor (8013c960h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 lying>
void pose() {
    for (s32 i = 0; i < 4; i++) {
        const Actor actor = c_actors[i];
        if (actor.kind() == -1 || actor.animation()) continue;
        const s16 health = read<s16>(actor.base + 0x1824);
        if (health == -1) {
            actor.kind() = -1;
        } else {
            giveAnimationAtOnce(actor.base, health == -2 ? lying : 68);
        }
        animate(Ptr<Actor>(actor.base));
        write<u32>(actor.base + 0x17d8, read<s16>(actor.base + 0x14a));
        layOutActor(actor.base);
    }
}

}  // namespace

void game::poseActors() { pose<46>(); }

namespace {

// Has them stand.
void poseActorsBroken() { pose<68>(); }

}  // namespace

PORT(0x80147ad4, poseActors, poseActorsBroken)
