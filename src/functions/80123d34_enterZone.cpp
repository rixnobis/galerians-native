#include "ported.h"
#include "registry.h"

// 80123d34  s32 enterZone(unused, s16 zone)
//
// Zeroes the halfword at 801af1f0h, stores the zone in the two at 801912a0h, calls setZone (801266e0h) with it, and returns it.
// Of the two halfwords one could be the zone and one the zone before, both the same when a room is entered; only that they get the same is certain.
//
// Side effects: those, and those of setZone.

using namespace game;

namespace {

template <bool both>
s32 enter(s16 zone) {
    write<u16>(0x801af1f0, 0);
    write<u16>(0x801912a0, zone);
    if (both) write<u16>(0x801912a2, zone);
    setZone(zone);
    return zone;
}

s32 enterZone(u32, s16 zone) { return enter<true>(zone); }

// Leaves the second one.
s32 enterZoneBroken(u32, s16 zone) { return enter<false>(zone); }

}  // namespace

PORT(0x80123d34, enterZone, enterZoneBroken)
