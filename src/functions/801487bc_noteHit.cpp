#include "ported.h"
#include "registry.h"

// 801487bc  void noteHit(const Actor* by, Actor* actor, u32 hit)
//
// Writes down that an actor was hit by another, with its heading, +1814h, as the direction: the halfword at +1770h is 1, the one at +1772h that heading, the word at +1754h the last argument, and the halfwords at +1774h and +1776h the number and the animation of the one who did it.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u16 way>
void note(u32 by, u32 actor, u32 hit) {
    write<u16>(actor + 0x1770, way);
    write<u16>(actor + 0x1772, read<u16>(by + 0x1814));
    write<u32>(actor + 0x1754, hit);
    write<u16>(actor + 0x1774, read<u16>(by));
    write<u16>(actor + 0x1776, read<u16>(by + 0x72));
}

void noteHit(u32 by, u32 actor, u32 hit) { note<1>(by, actor, hit); }

// As a hit of the other sort.
void noteHitBroken(u32 by, u32 actor, u32 hit) { note<2>(by, actor, hit); }

}  // namespace

PORT(0x801487bc, noteHit, noteHitBroken)
