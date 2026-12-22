#include "ported.h"
#include "registry.h"

// 80123e7c  void holdZone(const Object* object, s16 zone)
//
// Fixes the zone (see pickZone, 80123be0h) by hand. Sets the halfword at 801af1f0h to 1, which is one of the two that switch the search of pickZone off;
// keeps the object's zone of the moment, its byte at +11h, in the halfword at 801912a2h; stores the zone wanted at 801912a0h, what pickZone returns while it is
// off; and hands it to setZone. A negative zone means the object's own.
//
// 801266e0  void setZone(s16 zone)
//
// Stores its argument to the halfword at 801af2b0h.
//
// Side effects: those four halfwords. Neither returns anything.

using namespace game;

void game::setZone(s16 zone) { write<u16>(0x801af2b0, zone); }

namespace {

// Only stores the low byte.
void setZoneBroken(s16 zone) { write<u16>(0x801af2b0, zone & 0xff); }

template <bool own>
void hold(Ptr<u8> object, s16 zone) {
    write<u16>(0x801af1f0, 1);
    write<u16>(0x801912a2, object[0x11]);
    if (own && zone < 0) zone = object[0x11];
    write<u16>(0x801912a0, zone);
    setZone(zone);
}

}  // namespace

void game::holdZone(Ptr<u8> object, s16 zone) { hold<true>(object, zone); }

namespace {

// Holds a negative zone as it is.
void holdZoneBroken(Ptr<u8> object, s16 zone) { hold<false>(object, zone); }

}  // namespace

PORT(0x801266e0, setZone, setZoneBroken)
PORT(0x80123e7c, holdZone, holdZoneBroken)
