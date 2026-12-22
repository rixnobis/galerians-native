#include "ported.h"
#include "registry.h"

// 80148650  void keepHealth(Scene* scene)
//
// Writes the health of every actor that is there (+4 not -1), the halfword at +1824h, down in the scene, where setHealth (80147bfch) does too: the halfword at +868h + 4 * n, n being the signed one at +2 of the actor.
// The player isn't left out here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 first>
void keep(u32 scene) {
    for (s32 i = first; i < 4; i++) {
        const Actor actor = c_actors[i];
        if (actor.kind() == -1) continue;
        write<u16>(scene + 0x868 + read<s16>(actor.base + 2) * 4, read<u16>(actor.base + 0x1824));
    }
}

}  // namespace

void game::keepHealth(u32 scene) { keep<0>(scene); }

namespace {

// Leaves the player out.
void keepHealthBroken(u32 scene) { keep<1>(scene); }

}  // namespace

PORT(0x80148650, keepHealth, keepHealthBroken)
