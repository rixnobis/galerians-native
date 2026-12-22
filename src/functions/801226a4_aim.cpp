#include "ported.h"
#include "registry.h"

// 801226a4  void aim(Actor* actor)
//
// Picks whom the player turns to with a power. The direction to turn to, the halfword at +1812h of the actor, becomes the actor's heading first, and after that the direction (+1792h of the entry the actor has for each other one) of the first of these there is:
//   the one pickTargets (80148bb4h) returns when it only looks, for kind 1 when the halfword at 801af974h isn't zero and else for kind 0, if isActive (80122664h) says so
//   of the first three in the ranking at +17b0h, those above zero, the first active one that no wall is nearer than: firstWall (80125200h) toward a place 4000 away in that one's direction, whose distance, squared, has to be above the one in the entry (+1794h).
//       When the halfword at 8019321ch isn't zero walls don't matter. The number of the one chosen here, and only here, goes to the halfword at 80191282h
// The place is worked out in 4096ths and then cut to 16 bits, like the one it starts from.
// firstWall gets the place by address, on the stack.
//
// Side effects: those, and what firstWall leaves. Returns nothing.

using namespace game;

namespace {

template <s32 candidates>
void turnToTarget(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    const auto direction = [&](s32 other) { return actor.base + 0x1792 + other * 8; };
    write<u16>(actor.base + 0x1812, actor.heading());
    const s16 found = pickTargets(read<u16>(0x801af974) != 0, 1);
    if (found >= 0 && isActive(c_actors + found)) {
        write<u16>(actor.base + 0x1812, read<u16>(direction(found)));
        return;
    }
    for (s32 i = 0; i < candidates; i++) {
        const s16 other = read<s16>(actor.base + 0x17b0 + i * 2);
        if (other <= 0 || !isActive(c_actors + other)) continue;
        if (!read<s16>(0x8019321c)) {
            const Stack stack(4);
            const Ptr<s16> x{stack.address()}, z{stack.address() + 2};
            const Ptr<s32> position = actor.position();
            *x = u32(position[0] + library::rsin(read<s16>(direction(other))) * 4000) >> 12;
            *z = u32(position[2] + library::rcos(read<s16>(direction(other))) * 4000) >> 12;
            const u32 wall = firstWall(position[0] >> 12, position[2] >> 12, x, z);
            if (read<s32>(direction(other) + 2) >= read<s32>(wall)) continue;
        }
        write<u16>(0x80191282, other);
        write<u16>(actor.base + 0x1812, read<u16>(direction(other)));
        return;
    }
}

}  // namespace

void game::aim(Ptr<Actor> actor) { turnToTarget<3>(actor); }

namespace {

// Gives up after two.
void aimBroken(Ptr<Actor> actor) { turnToTarget<2>(actor); }

}  // namespace

PORT(0x801226a4, aim, aimBroken)
