#include "ported.h"
#include "registry.h"

// 8013a16c  s32 loadActorsModel(const Actor* actor, void* to)
//
// Reads the model of an actor from the archive at 801ad050h to the address given (loadAnyhow, 8011c454h). The number of the file is in a list of halfwords at 80192f18h, by the kind of the actor, the halfword at +4. Returns 1, or 0 without reading anything when the number is 0.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 list>
s32 load(u32 actor, u32 to) {
    const s16 number = read<s16>(list + read<s16>(actor + 4) * 2);
    if (!number) return 0;
    loadAnyhow(0x801ad050, number, to);
    return 1;
}

}  // namespace

s32 game::loadActorsModel(u32 actor, u32 to) { return load<0x80192f18>(actor, to); }

namespace {

// Starts one further on.
s32 loadActorsModelBroken(u32 actor, u32 to) { return load<0x80192f1a>(actor, to); }

}  // namespace

PORT(0x8013a16c, loadActorsModel, loadActorsModelBroken)
