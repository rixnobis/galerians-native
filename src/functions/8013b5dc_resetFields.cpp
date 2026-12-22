#include "ported.h"
#include "registry.h"

// 8013b5dc  void resetFields(Actor* actor)
//
// Sets some fields of an actor to where they start: the word at +1868h to 6, and to zero the halfwords at +1860h, +1862h, +1864h, +1866h and +186ch and the words at +1870h, +1874h and +1878h. What they are for isn't known yet.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 count>
void reset(u32 actor) {
    write<u32>(actor + 0x1868, count);
    for (u32 offset : {0x1860, 0x1862, 0x1864, 0x1866, 0x186c}) write<u16>(actor + offset, 0);
    for (u32 offset : {0x1870, 0x1874, 0x1878}) write<u32>(actor + offset, 0);
}

void resetFields(u32 actor) { reset<6>(actor); }

// Starts at 5.
void resetFieldsBroken(u32 actor) { reset<5>(actor); }

}  // namespace

PORT(0x8013b5dc, resetFields, resetFieldsBroken)
