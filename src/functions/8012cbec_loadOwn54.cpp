#include "ported.h"
#include "registry.h"

// 8012cbec  s32 loadOwn54(const Owner* owner, void* to)
//
// loadAnimations (8012cc4ch) for number 54 and an entry of the owner's own: claimEntry (8012ca08h), not shared. When it is there already, returns -1. Otherwise reads file 54 of the archive at 801acf60h to the address given (loadAnyhow, 8011c454h) and returns the number of the owner's own entry, the halfword at +0 from before and 1, with a sign.
//
// Side effects: those of the two.
//
// No session has called it.

using namespace game;

namespace {

template <s32 number>
s32 load(u32 owner, u32 to) {
    const s16 own = read<u16>(owner) + 1;
    if (claimEntry(owner, number, 0)) return -1;
    loadAnyhow(0x801acf60, number, to);
    return own;
}

}  // namespace

s32 game::loadOwn54(u32 owner, u32 to) { return load<54>(owner, to); }

namespace {

// Another one.
s32 loadOwn54Broken(u32 owner, u32 to) { return load<53>(owner, to); }

}  // namespace

PORT(0x8012cbec, loadOwn54, loadOwn54Broken)
