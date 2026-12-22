#include "ported.h"
#include "registry.h"

// 80143838  void takeDrug(Scene* scene, Actor* actor)
//
// Starts the animation of taking a drug, if the word at +66ch of the scene is the drug in use, as elsewhere: its number and 47, with setAnimation (8012d2b4h) at the usual speed, bit 6 of the flags set, which has the pose go over from the one before, and bit 2 cleared.
// The state becomes 5, bit 10 of the flags is set, the charge at +182eh becomes zero, and the halfword at 80191280h becomes 1.
//
// 8013d584  s16 asItIs(s16 number)
//
// Returns its argument. The number of the animation goes through it.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

s16 asItIs(s16 number) { return number; }
s16 asItIsBroken(s16 number) { return number + 1; }

template <s32 first>
void take(u32 scene, u32 base) {
    const Actor actor{base};
    write<u16>(base + 0x182e, 0);
    actor.flags() = (actor.flags() & ~4u) | 0x440;
    takeUsualSpeed(base);
    write<u16>(0x80191280, 1);
    giveAnimation(base, asItIs(read<u16>(scene + 0x66c) + first));
    actor.state() = 5;
}

}  // namespace

void game::takeDrug(u32 scene, u32 actor) { take<47>(scene, actor); }

namespace {

// The one before.
void takeDrugBroken(u32 scene, u32 actor) { take<46>(scene, actor); }

}  // namespace

PORT(0x8013d584, asItIs, asItIsBroken)
PORT(0x80143838, takeDrug, takeDrugBroken)
