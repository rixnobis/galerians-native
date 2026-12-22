#include "ported.h"
#include "registry.h"

// 8012cb58  s32 loadActorsAnimations(Actor* actor, void* to)
//
// Sees to it that an actor has its animations: the number of the file is in a list of halfwords at 801917b0h, by the kind of the actor, the halfword at +4. claimEntry (8012ca08h), not for a shared one, looks whether they are there, which returns -1. Otherwise the file is read from the archive at 801acf60h to the address given (loadAnyhow,
// 8011c454h), and the result is the actor's own entry: its number, the halfword at +0, plus one.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 there>
s32 load(u32 actor, u32 to) {
    const auto number = [&] { return read<s16>(0x801917b0 + read<s16>(actor + 4) * 2); };
    const s16 own = read<u16>(actor) + 1;
    if (claimEntry(actor, number(), 0)) return there;
    loadAnyhow(0x801acf60, number(), to);
    return own;
}

}  // namespace

s32 game::loadActorsAnimations(u32 actor, u32 to) { return load<-1>(actor, to); }

namespace {

// Says 0 when they are there.
s32 loadActorsAnimationsBroken(u32 actor, u32 to) { return load<0>(actor, to); }

}  // namespace

PORT(0x8012cb58, loadActorsAnimations, loadActorsAnimationsBroken)
