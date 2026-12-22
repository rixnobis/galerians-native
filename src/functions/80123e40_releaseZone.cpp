#include "ported.h"
#include "registry.h"

// 80123e40  void releaseZone(unused, s16 zone)
//
// Undoes holdZone (80123e7ch): zeroes the halfword at 801af1f0h, so that pickZone searches again, and hands zone to setZone (801266e0h). A negative zone means the
// one holdZone kept, the signed halfword at 801912a2h. The first argument is not looked at.
//
// Side effects: that halfword and the one of setZone. Returns nothing.

using namespace game;

namespace {

template <u32 kept>
void release(s16 zone) {
    write<u16>(0x801af1f0, 0);
    setZone(zone < 0 ? read<s16>(kept) : zone);
}

}  // namespace

void game::releaseZone(u32, s16 zone) { release<0x801912a2>(zone); }

namespace {

// Goes back to the zone that was being held.
void releaseZoneBroken(u32, s16 zone) { release<0x801912a0>(zone); }

}  // namespace

PORT(0x80123e40, releaseZone, releaseZoneBroken)
