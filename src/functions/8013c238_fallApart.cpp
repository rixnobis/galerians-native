#include "ported.h"
#include "registry.h"

// 8013c238  void fallApart(Actor* actor)
//
// A frame of an actor's parts falling, each for itself, once loosenParts (8013c14ch) has been there: all but the first. The place at +0a8h of the part moves by its speed at +0dch. As long as it is above the floor, y above 0, the speed loses 4 of y. Otherwise it bounces: y of the speed becomes 45 percent of its opposite, and when that is less than 16 it stays down, with 0 for both. Until then its place isn't put back
// to the floor.
// Then the matrix of the part is made from nothing but that place and the angles at +0ech, and copied to +88h, and the point at +0b8h goes through it, which is the new place at +0a8h, as in placePart (801457e4h). So a point that isn't (0, 0, 0) is added every frame.
//
// Side effects: those, in the GTE and in the matrix on top of the library's stack as well. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 percent>
void fall(u32 actor) {
    for (s16 i = 1; i < read<s16>(actor + 0x1398); i++) {
        const u32 part = actor + 0x88 + i * 244;
        const Ptr<s32> place{part + 0xa8}, speed{part + 0xdc};
        for (u32 k = 0; k < 3; k++) place[k] = place[k] + speed[k];
        if (place[1] > 0) {
            speed[1] = speed[1] - 4;
        } else {
            speed[1] = -speed[1] * percent / 100;
            if (speed[1] < 16) {
                speed[1] = 0;
                place[1] = 0;
            }
        }
        library::loadMatrix(0);
        library::moveMatrix(place[0], place[1], place[2]);
        library::turnMatrix(part + 0xec);
        library::copyMatrix(part + 0x88);
        library::setTranslation(read<u32>(0x801eb560));
        library::setRotation(read<u32>(0x801eb560));
        library::rotateAndTranslate(part + 0xb8, part + 0xa8, read<u32>(0x801e2594));
    }
}

void fallApart(u32 actor) { fall<45>(actor); }

// Bounces higher.
void fallApartBroken(u32 actor) { fall<50>(actor); }

}  // namespace

PORT(0x8013c238, fallApart, fallApartBroken)
