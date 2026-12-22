#include "effects.h"
#include "registry.h"

// 8013c620  void moveLooseParts(Actor* actor, s16 part)
//
// A frame of something that came off an actor, begun by cutOff (8013c3f4h) with one of its parts; 4 is something else than all the others, the part with two more after it that hang from it, 5 and 6, and for the others these are 8 and 9.
// While its height, the word at +0ach of the part, is above zero it flies. The three words from +0dch on are its speed: they are added to its place, at +0a8h, and then the one for y loses 12. The three angles at +0ech get 24 to 87, 16 to 79 and 24 to 87 more, by rand each. When that brought it down to zero or below, the halfword with the width of what
// runs out of it is 0: at +139ch of the actor for part 4, and at +13a2h for the others.
// Otherwise it lies on the floor: height 0 and angles 0, 0 and 1024. The two parts after it get their angles at +0c0h, only for x, for which there is a time in the halfword behind that width:
//   above 30     64 or 0, by bit 6 of rand, for the first and half of it, negative, for the second, so it twitches
//   1 to 30      the width for both, after it has grown by 16
//   0 or below   the width
// and the time goes down by one if it is above zero.
// In both cases the part's matrix, at +88h, is made from an empty one with that place and these angles (801877a4h and 80187a08h), and then the offset at +0b8h, with the matrix at the address in the word at 801eb560h, gives the place at +0a8h.
//
// Side effects: those, and the GTE's matrix. Returns nothing.

using namespace game;

namespace {

template <s32 gravity>
void move(u32 actor, s16 which) {
    const u32 part = actor + 136 + which * 244, width = actor + (which == 4 ? 0x139c : 0x13a2);
    const Ref<s32> height{part + 0xac};
    if (height <= 0) {
        write<u16>(part + 0xf0, 1024);
        write<s32>(height.address(), 0);
        write<u16>(part + 0xec, 0);
        write<u16>(part + 0xee, 0);
        const s16 left = read<s16>(width + 2);
        s16 first, second;
        if (left > 30) {
            write<u16>(width + 2, left - 1);
            first = library::rand() & 64;
            second = -first / 2;
        } else {
            if (left > 0) {
                write<u16>(width + 2, left - 1);
                write<u16>(width, read<u16>(width) + 16);
            }
            first = second = read<u16>(width);
        }
        const u32 angles = actor + 136 + (which == 4 ? 5 : 8) * 244 + 0xc0;
        setPoint(angles, first, 0, 0);
        setPoint(angles + 244, second, 0, 0);
    } else {
        for (u32 k = 0; k < 12; k += 4) write<u32>(part + 0xa8 + k, read<u32>(part + 0xa8 + k) + read<u32>(part + 0xdc + k));
        if (height <= 0) write<u16>(width, 0);
        write<u32>(part + 0xe0, read<u32>(part + 0xe0) - gravity);
        for (u32 k = 0; k < 3; k++) write<u16>(part + 0xec + k * 2, read<u16>(part + 0xec + k * 2) + (k == 1 ? 16 : 24) + library::rand() % 64);
    }
    library::loadMatrix(0);
    library::moveMatrix(read<s32>(part + 0xa8), height, read<s32>(part + 0xb0));
    library::turnMatrix(part + 0xec);
    library::copyMatrix(part + 0x88);
    library::setTranslation(read<u32>(0x801eb560));
    library::setRotation(read<u32>(0x801eb560));
    library::rotateAndTranslate(part + 0xb8, part + 0xa8, read<u32>(0x801e2594));
}

void moveLooseParts(u32 actor, s16 which) { move<12>(actor, which); }

// Falls more slowly.
void moveLoosePartsBroken(u32 actor, s16 which) { move<11>(actor, which); }

}  // namespace

PORT(0x8013c620, moveLooseParts, moveLoosePartsBroken)
