#include "ported.h"
#include "registry.h"

// 8012e178  void placeActor(Actor* actor, const s16* step)
//
// Puts an actor where its body is drawn: the place, the words at +17c8h and +17d0h, becomes the one at +218h and +220h, times 4096.
// With a second argument it is a move from where the actor was. The step, x at +0 and z at +4, turned by the heading at +1814h, is added: x grows by x cos + z sin, and z by z cos - x sin, or with the pose mirrored, x having the other sign, by z sin - x cos and z cos + x sin. It is mirrored when bit 0 of the flags is set,
// or, with bit 14 of the halfword at +62h of the current frame set, when it isn't. Then keepOut (801211a8h), from the old place to the new one in whole units, may correct it, and only if it does the place is written again. With bit 20 of the flags set nothing is in the way.
//
// Side effects: the place, and keepOut's. Returns nothing.

using namespace game;

namespace {

template <u16 turnsMirror>
void place(u32 pointer, u32 step) {
    const Actor actor{pointer};
    const Ptr<s32> position = actor.position();
    const s32 fromX = position[0], fromZ = position[2];
    s32 x = read<s32>(pointer + 0x218) << 12, z = read<s32>(pointer + 0x220) << 12;
    position[0] = x;
    position[2] = z;
    if (!step) return;
    bool mirrored = actor.flags() & 1;
    if ((*actor.frame()).flags() & turnsMirror) mirrored = !mirrored;
    const s16 heading = actor.heading();
    const s32 cosine = library::rcos(heading), sine = library::rsin(heading);
    const s32 dx = mirrored ? -read<s16>(step) : s32(read<s16>(step)), dz = read<s16>(step + 4);
    x += dx * cosine + dz * sine;
    z += dz * cosine - dx * sine;
    position[0] = x;
    position[2] = z;
    if (actor.flags() & 0x100000) return;
    const Stack stack(8);
    const Ptr<s32> toX{stack.address()}, toZ{stack.address() + 4};
    *toX = x >> 12;
    *toZ = z >> 12;
    if (!keepOut(fromX >> 12, fromZ >> 12, toX, toZ)) return;
    position[0] = *toX << 12;
    position[2] = *toZ << 12;
}

}  // namespace

void game::placeActor(u32 actor, u32 step) { place<0x4000>(actor, step); }

namespace {

// Doesn't look at the frame.
void placeActorBroken(u32 actor, u32 step) { place<0>(actor, step); }

}  // namespace

PORT(0x8012e178, placeActor, placeActorBroken)
