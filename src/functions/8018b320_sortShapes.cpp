#include "ported.h"
#include "registry.h"

// 8018b320  void sortShapes(u32 part)
//
// Fills in the four records of 24 bytes from +32 of a part on, by which its shapes are drawn, one for each kind. The part begins with the addresses of the four lists of primitives (see setTexture, 8018a8d0h), and from +16 on it has those of four lists of what they are made from. In a record, the word at +4 is the number of shapes, those at +8 and +12 are where the first shape
// is and what is behind its two primitives, 84, 68, 108 and 84 bytes into the list, the one at +16 is where the other list has its first one, behind 4 bytes, and the one at +20 is 0. If there is any, the colour in the three bytes from +24 on is 128 each, and the byte behind it, the kind of the primitive, is the one at +3 of what the word at +12 of the other list points at.
// The word at +0 isn't touched.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 grey>
void sort(Ptr<u32> part) {
    constexpr u32 c_behind[] = {84, 68, 108, 84};
    for (s32 kind = 0; kind < 4; kind++) {
        const u32 record = part.address() + 32 + kind * 24, primitives = part[kind], shapes = part[4 + kind];
        write<u32>(record + 4, read<u16>(primitives));
        write<u32>(record + 20, 0);
        write<u32>(record + 8, part[kind] + 4);
        write<u32>(record + 12, part[kind] + c_behind[kind]);
        write<u32>(record + 16, shapes + 4);
        if (!read<u32>(record + 4)) continue;
        for (const u32 k : {26, 25, 24}) write<u8>(record + k, grey);
        write<u8>(record + 27, read<u8>(read<u32>(shapes + 12) + 3));
    }
}

void sortShapes(Ptr<u32> part) { sort<128>(part); }
void sortShapesBroken(Ptr<u32> part) { sort<127>(part); }

}  // namespace

PORT(0x8018b320, sortShapes, sortShapesBroken)
