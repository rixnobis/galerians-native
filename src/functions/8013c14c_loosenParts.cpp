#include "ported.h"
#include "registry.h"

// 8013c14c  void loosenParts(Actor* actor)
//
// Gets the parts of an actor ready to fall apart, as fallApart (8013c238h) has them do: all but the first, 244 bytes each from +88h on, as many as the signed halfword at +1398h says, which counts the first. The angles at +0c0h of each are copied to +0ech, the place in its matrix at +88h, by the library's loadMatrix and out of the top of its stack, goes to the three words at +0a8h, and the
// speed in the three at +0dch becomes 0. The library's stack is as before at the end.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 count>
void loosen(u32 actor) {
    library::pushMatrix();
    for (s16 i = 1; i < read<s16>(actor + 0x1398); i++) {
        const u32 part = actor + 0x88 + i * 244;
        for (s32 k = 0; k < count; k++) write<u16>(part + 0xec + k * 2, read<u16>(part + 0xc0 + k * 2));
        library::loadMatrix(part + 0x88);
        const u32 matrix = read<u32>(0x801eb560);
        for (u32 k = 0; k < 3; k++) write<u32>(part + 0xa8 + k * 4, read<u32>(matrix + 20 + k * 4));
        for (u32 k = 0; k < 3; k++) write<u32>(part + 0xdc + k * 4, 0);
    }
    library::popMatrix();
}

void loosenParts(u32 actor) { loosen<3>(actor); }

// Forgets one of the angles.
void loosenPartsBroken(u32 actor) { loosen<2>(actor); }

}  // namespace

PORT(0x8013c14c, loosenParts, loosenPartsBroken)
