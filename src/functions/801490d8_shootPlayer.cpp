#include "ported.h"
#include "registry.h"

// 801490d8  s32 shootPlayer(const Actor* from, u8 kind, u16 charge, u32 hit)
//
// Lets an actor hit the player from afar, if it can. The player has to be less than 45 degrees off the way the actor is heading, by the direction it is in, +1792h, and the state of the player has to be one stateClass (801402ach) gives more than 0 for, with bit 15 of its flags clear. And there may be no wall
// between the two: firstWall (80125200h) toward a point 4000 away in that direction has to give more than the square of the distance, the word at +1794h.
// Then what resolveHits (801486a4h) finds in the player: 2 at +1770h, the heading of the actor at +1772h, its number at +1774h and its animation at +1776h, the second argument at +1758h, the third at +175ah, and the fourth, if it isn't zero, at +1754h. Returns 1, or 0 when it can't.
//
// Side effects: those, and those of firstWall.

using namespace game;

namespace {

template <s32 most>
s32 shoot(u32 base, u8 kind, u16 charge, u32 hit) {
    const Actor from{base}, player = *c_actors;
    const s16 direction = from.bearing(0), off = wrapAngle(direction - from.heading());
    if ((off < 0 ? -off : off) >= most) return 0;
    if (s16(stateClass(c_actors)) <= 0 || player.flags() & 0x8000) return 0;
    const s32 x = from.position()[0], z = from.position()[2];
    const Stack stack(4);
    const Ptr<s16> to{stack.address()};
    to[0] = (x + library::rsin(direction) * 4000) >> 12;
    to[1] = (z + library::rcos(direction) * 4000) >> 12;
    const u32 found = firstWall(x >> 12, z >> 12, to, to + 1);
    if (read<u32>(base + 0x1794) >= read<u32>(found)) return 0;
    player.nextHit() = 2;
    player.hitDirection() = u16(from.heading());
    player.hitter() = u16(from.number());
    player.hitterAnimation() = u16(from.animation());
    write<u8>(player.base + 0x1758, kind);
    write<u16>(player.base + 0x175a, charge);
    if (hit) player.nextHitBy() = hit;
    return 1;
}

s32 shootPlayer(u32 from, u8 kind, u16 charge, u32 hit) { return shoot<512>(from, kind, charge, hit); }

// 90 degrees.
s32 shootPlayerBroken(u32 from, u8 kind, u16 charge, u32 hit) { return shoot<1024>(from, kind, charge, hit); }

}  // namespace

PORT(0x801490d8, shootPlayer, shootPlayerBroken)
