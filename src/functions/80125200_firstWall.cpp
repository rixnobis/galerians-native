#include "ported.h"
#include "registry.h"

// 80125200  Hit* firstWall(s16 x, s16 z, s16* toX, s16* toZ)
//
// How far one gets on the way from (x, z) to the place in the two halfwords before one of the room's walls: those measureRoom (8012e868h) goes through, 16 bytes each, two ends of two words, from +31b0h of the room's data, as many as the halfword at
// +31ach says, each parallel to an axis. For every wall crossingOf (80121a88h) crosses, nearer than the ones before, the place becomes that of the crossing, so what is tested against the walls after it is only the way that is left.
// The result is at 801adc78h, whose address is returned: the square of the distance, a word, and a halfword at +4, which is -1 when there was no wall in the way, and else 1 for a wall along z and 0 for any other. Without a wall the distance is
// to the place asked for. Crossings a wall says are none by returning 0, those of one along z that ends at z = 0, are missed.
// The last difference is left in the vector the word at 801eb548h points at, at +0 and +8.
//
// Side effects: those.

using namespace game;

namespace {

template <bool nearest>
u32 find(s16 x, s16 z, Ptr<s16> toX, Ptr<s16> toZ) {
    const u32 data = room(), walls = data + 0x31b0;
    const s16 count = read<s16>(data + 0x31ac);
    const u32 none = 0x7fffffff;
    u32 distance = none;
    s32 found = 0;
    const auto square = [](s32 dx, s32 dz) {
        const Ptr<s32> difference{read<u32>(0x801eb548)};
        difference[0] = dx;
        difference[2] = dz;
        return u32(dx) * dx + u32(dz) * dz;
    };
    for (s32 i = 0; i < count; i++) {
        const Ptr<u32> wall{walls + i * 16};
        const Crossing crossing = crossingOf(wall[0], wall[1], wall[2], wall[3], x, z, *toX, *toZ);
        if (!crossing.result) continue;
        const u32 candidate = square(crossing.x - x, crossing.y - z);
        if (nearest ? candidate >= distance : distance != none) continue;
        found = i;
        *toX = crossing.x;
        *toZ = crossing.y;
        distance = candidate;
    }
    const u32 result = 0x801adc78;
    if (distance == none) {
        distance = square(x - *toX, z - *toZ);
        write<u16>(result + 4, 0xffff);
    } else {
        write<u16>(result + 4, read<u32>(walls + found * 16) == read<u32>(walls + found * 16 + 8));
    }
    write<u32>(result, distance);
    return result;
}

}  // namespace

u32 game::firstWall(s16 x, s16 z, Ptr<s16> toX, Ptr<s16> toZ) { return find<true>(x, z, toX, toZ); }

namespace {

// Takes the first one it crosses.
u32 firstWallBroken(s16 x, s16 z, Ptr<s16> toX, Ptr<s16> toZ) { return find<false>(x, z, toX, toZ); }

}  // namespace

PORT(0x80125200, firstWall, firstWallBroken)
