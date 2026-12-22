#include "ported.h"
#include "registry.h"

// 80146f54  void dropPieces(Thing* thing)
//
// A frame of a thing's parts falling after breakThing (80146e08h), all of them. The place at +0a8h of a part moves by the speed at +0dch. As long as y isn't below 0 the speed loses 12 of y; once it is, y becomes 0 and all three of the speed a tenth, toward zero, so it sinks in and comes back again, slower each time, instead of bouncing.
// Then the matrix at +88h is made from the place alone, without turning, and the point at +0b8h goes through it, as in placePart (801457e4h), which gives the new place.
//
// Side effects: those, in the GTE and in the matrix on top of the library's stack as well. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 fall>
void drop(u32 thing) {
    for (s16 i = 0; i < read<s16>(thing + 0x996); i++) {
        const u32 part = thing + 12 + i * 244;
        const Ptr<s32> place{part + 0xa8}, speed{part + 0xdc};
        for (u32 k = 0; k < 3; k++) place[k] = place[k] + speed[k];
        if (place[1] < 0) {
            place[1] = 0;
            for (u32 k = 0; k < 3; k++) speed[k] = speed[k] / 10;
        } else {
            speed[1] = speed[1] - fall;
        }
        library::loadMatrix(0);
        library::moveMatrix(place[0], place[1], place[2]);
        library::copyMatrix(part + 0x88);
        library::setTranslation(read<u32>(0x801eb560));
        library::setRotation(read<u32>(0x801eb560));
        library::rotateAndTranslate(part + 0xb8, part + 0xa8, read<u32>(0x801e2594));
    }
}

void dropPieces(u32 thing) { drop<12>(thing); }

// Falls slower.
void dropPiecesBroken(u32 thing) { drop<11>(thing); }

}  // namespace

PORT(0x80146f54, dropPieces, dropPiecesBroken)
