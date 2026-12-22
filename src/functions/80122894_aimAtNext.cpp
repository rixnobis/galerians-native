#include "ported.h"
#include "registry.h"

// 80122894  void aimAtNext(Actor* player)
//
// Turns the player, who is about to use a power, to the next actor there is, by number, from the one in the halfword at 80191282h on, which aim (801226a4h) sets; when that is negative nothing happens. Up to three times the number goes up by one, from 3 to 1, and the actor with it is the one when
//   it isn't dead (state 24), it is there (kind not -1), and neither bit 15 nor bit 26 of its flags is set
//   its direction, at +1792h of the entry the player has for it, is less than 512 from the player's heading, the halfword at +1814h (wrapAngle, 8012cf4ch)
//   no wall is as near as it: firstWall (80125200h) from the player's place toward one 4000 away in that direction, and the distance there, squared, is above the one in the entry, at +1794h, both with a sign
// The direction becomes the player's heading then. The number stays what it was last, also when no one was found.
// firstWall gets the place by address, on the stack.
//
// Side effects: those, and what firstWall leaves. Returns nothing.

using namespace game;

namespace {

template <s32 reach>
void turn(u32 player) {
    const Ref<s16> chosen(0x80191282);
    if (chosen < 0) return;
    for (s32 tries = 0; tries < 3; tries++) {
        write<s16>(chosen.address(), chosen < 3 ? chosen + 1 : 1);
        const s16 other = chosen;
        const u32 actor = c_actors[other].base;
        if (read<u16>(actor + 0x185c) == 24 || read<s16>(actor + 4) == -1 || read<u32>(actor + 0x1858) & 0x4008000) continue;
        const u32 entry = player + 0x1790 + other * 8;
        const s32 angle = wrapAngle(read<u16>(entry + 2) - read<u16>(player + 0x1814));
        if ((angle < 0 ? -angle : angle) >= 512) continue;
        const s32 x = read<s32>(player + 0x17c8), z = read<s32>(player + 0x17d0);
        const Stack stack(8);
        const Ptr<s16> toX{stack.address()}, toZ{stack.address() + 2};
        *toX = (x + library::rsin(read<s16>(entry + 2)) * reach) >> 12;
        *toZ = (z + library::rcos(read<s16>(entry + 2)) * reach) >> 12;
        const u32 wall = firstWall(x >> 12, z >> 12, toX, toZ);
        if (read<s32>(entry + 4) >= read<s32>(wall)) continue;
        write<u16>(player + 0x1814, read<u16>(entry + 2));
        return;
    }
}

void aimAtNext(u32 player) { turn<4000>(player); }

// Looks half as far.
void aimAtNextBroken(u32 player) { turn<2000>(player); }

}  // namespace

PORT(0x80122894, aimAtNext, aimAtNextBroken)
