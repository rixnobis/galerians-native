#include "ported.h"
#include "registry.h"

// 8013d590  s32 whereHit(const Actor* actor, s16 x, s16 z, s16* toX, s16* toZ, u32* distance)
//
// Where something on its way from (x, z) to the place at toX and toZ gets to an actor, taken for a square of 240 around the place of its part 1, the words at +218h and +220h, of which only the low halves are used. crossing (80121a88h) says where each of the four sides is crossed, and the nearest one, by the square of the distance,
// as 32 bits without a sign, becomes the place at toX and toZ, which the sides after it are then compared with. The square of the distance goes to the last word.
// Returns 0, with 0 for the distance, when no side is crossed. Otherwise 1, or 2 when the middle of the actor is nearer to the camera than what was hit, so when it is behind the actor. The camera is at the halfwords at +6 and +0ah of what currentZoneData (80123e0ch) gives, and what was hit is taken from the last side
// looked at: crossing leaves the place it went to there, when that side isn't crossed.
// A side along z that ends at z = 0 counts as not crossed: see crossing.
// The last difference is left in the vector the word at 801eb548h points at, at +0 and +8.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 half>
s32 find(u32 base, s16 x, s16 z, Ptr<s16> toX, Ptr<s16> toZ, u32 distance) {
    const auto squared = [](s32 dx, s32 dz) {
        const Ptr<s32> difference{read<u32>(0x801eb548)};
        difference[0] = dx;
        difference[2] = dz;
        return u32(dx * dx) + u32(dz * dz);
    };
    const Ref<s32> middleX{base + 0x218}, middleZ{base + 0x220};
    const s16 left = middleX - half, right = middleX + half, low = middleZ - half, high = middleZ + half;
    constexpr u32 none = 0x7fffffff;
    u32 nearest = none;
    Crossing found{};
    const auto side = [&](s16 x0, s16 z0, s16 x1, s16 z1) {
        found = crossingOf(x0, z0, x1, z1, x, z, *toX, *toZ);
        if (!found.result) return;
        const u32 square = squared(found.x - x, found.y - z);
        if (square >= nearest) return;
        nearest = square;
        *toX = found.x;
        *toZ = found.y;
    };
    side(left, low, right, low);
    side(left, low, left, high);
    side(right, low, right, high);
    side(left, high, right, high);
    write<u32>(distance, nearest == none ? 0 : nearest);
    if (nearest == none) return 0;
    const u32 zone = currentZoneData(c_scene);
    const s16 cameraX = read<s16>(zone + 6), cameraZ = read<s16>(zone + 10);
    const u32 toPlace = squared(cameraX - found.x, cameraZ - found.y);
    return squared(cameraX - middleX, cameraZ - middleZ) < toPlace ? 2 : 1;
}

s32 whereHit(u32 actor, s16 x, s16 z, Ptr<s16> toX, Ptr<s16> toZ, u32 distance) { return find<120>(actor, x, z, toX, toZ, distance); }

// Takes it for a bit wider.
s32 whereHitBroken(u32 actor, s16 x, s16 z, Ptr<s16> toX, Ptr<s16> toZ, u32 distance) { return find<121>(actor, x, z, toX, toZ, distance); }

}  // namespace

PORT(0x8013d590, whereHit, whereHitBroken)
