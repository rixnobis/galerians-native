#include "ported.h"
#include "registry.h"

// 8013ad60  void placeFigureParts(u32, const s16* places, s16 count)
//
// Gets the parts of the figure at 801c15f0h ready, 244 bytes each: the number of the part goes to the halfword at +0, its place, three halfwords with a sign from the list, to the words at +0c8h, and the point at +0b8h, three halfwords, becomes 0. The first part has number 0 and is at (0, 0, 0), not in the list, and its point is left alone. The count is with it.
// The angles at +0c0h aren't touched. The first argument isn't used.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 first>
void place(Ptr<s16> places, s16 count) {
    const u32 parts = 0x801c15f0;
    write<u16>(parts, 0);
    for (u32 k = 0; k < 3; k++) write<u32>(parts + 0xc8 + k * 4, 0);
    for (s32 i = 1; i < count; i++) {
        const u32 part = parts + i * 244;
        write<u16>(part, i);
        for (u32 k = 0; k < 3; k++) write<s32>(part + 0xc8 + k * 4, places[(i - first) * 3 + k]);
        for (u32 k = 0; k < 3; k++) write<u16>(part + 0xb8 + k * 2, 0);
    }
}

}  // namespace

void game::placeFigureParts(u32, Ptr<s16> places, s16 count) { place<1>(places, count); }

namespace {

// Takes the first place to be that of the first part.
void placeFigurePartsBroken(u32, Ptr<s16> places, s16 count) { place<0>(places, count); }

}  // namespace

PORT(0x8013ad60, placeFigureParts, placeFigurePartsBroken)
