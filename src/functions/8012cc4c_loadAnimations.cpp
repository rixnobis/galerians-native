#include "ported.h"
#include "registry.h"

// 8012cc4c  s32 loadAnimations(Owner* owner, void* to, s16 id)
//
// Sees to it that the entry with that number is in the table claimEntry (8012ca08h) keeps: asks that function, for a shared one. When it is there, returns -1. Otherwise reads the file with the same number from the archive at 801acf60h to the address given (loadMeanwhile, 8011c2a4h), and returns the signed halfword at 801bc158h, the
// index of the entry claimEntry has just taken for it, as it is after the loading. That the files are animations is a guess, by what the table's entries are used for.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 there>
s32 load(u32 owner, u32 to, s16 id) {
    if (claimEntry(owner, id, 1)) return there;
    loadMeanwhile(0x801acf60, id, to);
    return read<s16>(0x801bc158);
}

}  // namespace

s32 game::loadAnimations(u32 owner, u32 to, s16 id) { return load<-1>(owner, to, id); }

namespace {

// Says 0 when it is there.
s32 loadAnimationsBroken(u32 owner, u32 to, s16 id) { return load<0>(owner, to, id); }

}  // namespace

PORT(0x8012cc4c, loadAnimations, loadAnimationsBroken)
