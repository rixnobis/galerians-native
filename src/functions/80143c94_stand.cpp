#include "ported.h"
#include "registry.h"

// 80143c94  void stand(Actor* actor)
//
// Has an actor stand. The number is one of four halfwords an actor has at 801b24f8h + 8 * its number, the first for standing and the others for ways to go: resetNumbers (8012e3a8h) sets them to 68, 71, 74 and 77. This is the 68, and where it still is that, the halfword at +182ch is added.
// With bit 18 of the flags set it is the one that starts as 71, by the same rule, and the angles x and z of part 0 become zero.
// The animation starts with setAnimation (8012d2b4h), at speed 100, and the state becomes 0, when the state isn't 0 or it isn't the animation there is, bit 14 left out of the comparison; bit 6 of the flags is set for that, which has the pose go over from the one before.
// Otherwise only when the animation has ended, by bit 1 of the flags: with bit 2 set, and with bit 6 only when the number has bit 14.
// The original compares once more there, with a value it has just read, which is always equal.
// The most it turns in a frame, +181ah, becomes 128.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 again>
void standWith(u32 base) {
    const Actor actor{base};
    const Ptr<u16> numbers{0x801b24f8 + s16(actor.number()) * 8};
    const u16 variant = read<u16>(base + 0x182c);
    write<u16>(base + 0x181a, 128);
    u16 number = numbers[0];
    if (number == 68) number += variant;
    if (actor.flags() & 0x40000) {
        write<u16>(base + 0x148, 0);
        write<u16>(base + 0x14c, 0);
        number = numbers[1];
        if (number == 71) number += variant;
    }
    if (actor.state() || actor.animation() != (number & 0xbfff)) {
        actor.state() = 0;
        actor.flags() |= 0x40;
    } else {
        if (actor.animation() != number) actor.flags() |= 0x40;
        if (!(actor.flags() & 2)) return;
        actor.flags() |= again;
    }
    write<u16>(base + 0x74, 100);
    giveAnimation(base, number);
}

}  // namespace

void game::stand(u32 actor) { standWith<4>(actor); }

namespace {

// Starts it again without bit 2.
void standBroken(u32 actor) { standWith<0>(actor); }

}  // namespace

PORT(0x80143c94, stand, standBroken)
