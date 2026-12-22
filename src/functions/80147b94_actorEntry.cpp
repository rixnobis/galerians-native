#include "ported.h"
#include "registry.h"

// 80147b94  s16 actorEntry(const Scene* scene, s16 which)
//
// Returns -1 when the actor with that number, one of the four at 801c1778h, isn't in use. Otherwise looks up two tables. The word at +2ch of the scene is the address
// of data with 16 bytes per actor, and the signed halfword at +24h + 16 * which there is an index; the result is the signed halfword at +868h + 4 * index
// of the scene itself. What it is for is not known from here.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 stride>
s16 look(Ptr<Scene> scene, s16 which) {
    if ((*(c_actors + which)).kind() == -1) return -1;
    const s32 index = read<s16>((*scene).events() + 0x24 + which * 16);
    return read<s16>(scene.address() + 0x868 + index * stride);
}

}  // namespace

s16 game::actorEntry(Ptr<Scene> scene, s16 which) { return look<4>(scene, which); }

namespace {

// Takes the second table for one of plain halfwords.
s16 actorEntryBroken(Ptr<Scene> scene, s16 which) { return look<2>(scene, which); }

}  // namespace

PORT(0x80147b94, actorEntry, actorEntryBroken)
