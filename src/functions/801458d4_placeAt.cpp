#include "ported.h"
#include "registry.h"

// 801458d4  void placeAt(Actor* actor, int x, int z)
//
// Puts an actor somewhere and stops it. x and z are positions with 12 fractional bits.
//   +17c8h, +17d0h  x and z as they come
//   +218h, +220h    x and z shifted right by 12, with their sign: the position the other functions read
//   +17d4h, +17dch  words, zeroed
//   +148h, +14ch, +15ch, +160h, +17b8h  halfwords, zeroed
//   +1858h          bit 8 of the flags is cleared
//
// Side effects: those fields. Returns nothing.

using namespace game;

namespace {

struct Placed : View {
    static constexpr u32 c_size = 0x185c;  // at least
    FIELD(s32, x, 0x218)
    FIELD(s32, z, 0x220)
    FIELD(s32, fineX, 0x17c8)
    FIELD(s32, fineZ, 0x17d0)
    FIELD(u32, moveX, 0x17d4)
    FIELD(u32, moveZ, 0x17dc)
    FIELD(u32, flags, 0x1858)
};

template <u32 flag>
void place(Ptr<Placed> pointer, s32 x, s32 z) {
    const Placed actor = *pointer;
    actor.fineX() = x;
    actor.fineZ() = z;
    actor.x() = x >> 12;
    actor.z() = z >> 12;
    actor.moveX() = 0;
    actor.moveZ() = 0;
    for (u32 offset : {0x148, 0x14c, 0x15c, 0x160, 0x17b8}) write<u16>(actor.base + offset, 0);
    actor.flags() &= ~flag;
}

}  // namespace

void game::placeAt(Ptr<Actor> actor, s32 x, s32 z) { place<0x100>(Ptr<Placed>(actor.address()), x, z); }

namespace {

// Clears the wrong bit.
void placeAtBroken(Ptr<Actor> actor, s32 x, s32 z) { place<0x80>(Ptr<Placed>(actor.address()), x, z); }

}  // namespace

PORT(0x801458d4, placeAt, placeAtBroken)
