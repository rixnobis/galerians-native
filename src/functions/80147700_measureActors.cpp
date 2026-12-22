#include "ported.h"
#include "registry.h"

// 80147700  void measureActors()
//
// Fills in, for every pair of actors that are both there (the halfword at +4 isn't -1), how far apart they are and which way, in the entries sortOthers (801435b0h) ranks: 8 bytes for each
// other actor from +1790h, with the direction at +2 and the distance at +4. The place of an actor is that of its part 1, the translation of its matrix, without the height.
// The distance is dx * dx + dz * dz in 32 bits, never rooted, and is the same in the two entries. The direction is the library's ratan2(dx, dz), cut to 12 bits, d being the one with the lower number less
// the other: that is the direction from the higher number to the lower. The lower one gets the opposite, half a turn (2048) further.
// The difference is also left in the vector the word at 801eb548h points at, x at +0 and z at +8.
// Then calls sortOthers for the four of them, there or not.
//
// Side effects: those entries, the vector, what sortOthers writes. The halfword at +0 of an entry isn't touched. Returns nothing.

using namespace game;

namespace {

template <s32 opposite>
void measure() {
    for (s32 j = 0; j < 4; j++) {
        if ((*(c_actors + j)).kind() == -1) continue;
        for (s32 i = 0; i < j; i++) {
            const Actor lower = c_actors[i], higher = c_actors[j];
            if (lower.kind() == -1) continue;
            const Ptr<s32> from = higher.parts()[1].joint(), to = lower.parts()[1].joint();
            const Ptr<s32> difference{read<u32>(0x801eb548)};
            const s32 dx = u32(to[0]) - from[0], dz = u32(to[2]) - from[2];
            difference[0] = dx;
            difference[2] = dz;
            const u32 distance = u32(dx) * dx + u32(dz) * dz;
            const u32 ofLower = lower.base + 0x1790 + j * 8, ofHigher = higher.base + 0x1790 + i * 8;
            write<u32>(ofLower + 4, distance);
            write<u32>(ofHigher + 4, distance);
            const s32 direction = library::ratan2(difference[0], difference[2]) & 0xfff;
            write<u16>(ofHigher + 2, direction);
            write<u16>(ofLower + 2, (direction + opposite) & 0xfff);
        }
    }
    for (s32 i = 0; i < 4; i++) sortOthers(c_actors + i);
}

}  // namespace

void game::measureActors() { measure<2048>(); }

namespace {

// Gives both the same direction.
void measureActorsBroken() { measure<0>(); }

}  // namespace

PORT(0x80147700, measureActors, measureActorsBroken)
