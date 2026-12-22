#include "ported.h"
#include "registry.h"

// 80123be0  s16 pickZone(Object* object, int x, int y)
//
// Finds which zone of the floor a point is in and leaves the answer in the object: the byte at +11h is the zone it is in now, the one at +12h
// receives the zone to change to, or 255 for no change.
// The word at +1ch of the object points at a list of 36-byte entries, ended by a negative halfword:
//   +0 s16  anything not negative      +2 s16  number of the zone      +4  four points
// The points are a quadrilateral tested as two triangles, 1-2-3 and 2-3-4, with pointInTriangle (801232b8h). Entries can overlap. If any of the
// entries the point is in has the number of the current zone, nothing changes; otherwise it is the first of them. A point in no
// entry changes nothing either.
// Returns the number of the zone to be in: the current one, or the new one, as 16 bits even though only 8 are stored.
// When the halfword at 801af1f0h or the one at 801adc8ah is 1, the search is off: it stores 255 and returns the signed halfword at 801912a0h.
// The zones look like those of the fixed cameras; the callers will tell.
//
// Side effects: the byte at +12h, and the point, stored to the two words at 801adc28h, unless the search is off.

using namespace game;

namespace {

struct Zone : View {
    static constexpr u32 c_size = 36;
    FIELD(s16, used, 0)
    FIELD(s16, number, 2)
    FIELD_ARRAY(Point, corners, 4)
};

constexpr u8 NO_CHANGE = 255;

template <bool first>
s16 pick(Ptr<u8> object, s32 x, s32 y) {
    const Ref<u8> current = object[0x11], next = object[0x12];
    Ptr<Zone> zone{read<u32>(object.address() + 0x1c)};
    if (read<s16>(0x801af1f0) == 1 || read<s16>(0x801adc8a) == 1) {
        write<u8>(next.address(), NO_CHANGE);
        return read<s16>(0x801912a0);
    }
    write<s32>(0x801adc28, x);
    write<s32>(0x801adc2c, y);
    const Vector at{x, y};
    s16 found = -1;
    for (; (*zone).used() >= 0; ++zone) {
        const Ptr<Point> corners = (*zone).corners();
        const Vector a = corners[0].value(), b = corners[1].value(), c = corners[2].value(), d = corners[3].value();
        if (triangleTest(at, a, b, c) != INSIDE && triangleTest(at, b, c, d) != INSIDE) continue;
        const s16 number = (*zone).number();
        if (number == current) {
            found = -1;
            break;
        }
        if (!first || found < 0) found = number;
    }
    if (found < 0) {
        write<u8>(next.address(), NO_CHANGE);
        return current;
    }
    write<u8>(next.address(), found);
    return found;
}

}  // namespace

s16 game::pickZone(Ptr<u8> object, s32 x, s32 y) { return pick<true>(object, x, y); }

namespace {

// Takes the last one where zones overlap.
s16 pickZoneBroken(Ptr<u8> object, s32 x, s32 y) { return pick<false>(object, x, y); }

}  // namespace

PORT(0x80123be0, pickZone, pickZoneBroken)
