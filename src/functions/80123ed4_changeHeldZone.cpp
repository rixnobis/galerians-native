#include "ported.h"
#include "registry.h"

// 80123ed4  s32 changeHeldZone(u32 unknown, s16 zone)
//
// When the zone is held, by a 1 in the halfword at 801af1f0h (holdZone, 80123e7ch), another one is: setZone (801266e0h). Returns 1 then, and else 0. The first argument isn't looked at.
//
// Side effects: that.
//
// No session has called it.

using namespace game;

namespace {

template <s16 held>
s32 change(s16 zone) {
    if (read<s16>(0x801af1f0) != held) return 0;
    setZone(zone);
    return 1;
}

s32 changeHeldZone(u32, s16 zone) { return change<1>(zone); }

// When it isn't held.
s32 changeHeldZoneBroken(u32, s16 zone) { return change<0>(zone); }

}  // namespace

PORT(0x80123ed4, changeHeldZone, changeHeldZoneBroken)
