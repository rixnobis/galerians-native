#include "ported.h"
#include "registry.h"

// 80146e08  void breakThing(Thing* thing)
//
// Breaks a thing apart, for placeThing (80146c08h) when the halfword at +99eh is 1: every part of it, 244 bytes each from +0ch on, as many as the signed halfword at +996h says, begins at the place in the matrix of the first, at +94h of the thing, which stays on top of the library's stack, by the three words at +0a8h of the part. The speed at +0dch of it is made with rand: -64 to 63 for x and z, and 0 to 99 for y, up.
// The angles at +0c0h are copied to +0ech, though dropPieces (80146f54h) doesn't use them.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 up>
void breaks(u32 thing) {
    for (s16 i = 0; i < read<s16>(thing + 0x996); i++) {
        library::loadMatrix(thing + 0x94);
        const u32 part = thing + 12 + i * 244, matrix = read<u32>(0x801eb560);
        for (u32 k = 0; k < 3; k++) write<u32>(part + 0xa8 + k * 4, read<u32>(matrix + 20 + k * 4));
        write<s32>(part + 0xdc, library::rand() % 128 - 64);
        write<s32>(part + 0xe0, library::rand() % up);
        write<s32>(part + 0xe4, library::rand() % 128 - 64);
        for (u32 k = 0; k < 6; k += 2) write<u16>(part + 0xec + k, read<u16>(part + 0xc0 + k));
    }
}

void breakThing(u32 thing) { breaks<100>(thing); }

// Not as high.
void breakThingBroken(u32 thing) { breaks<99>(thing); }

}  // namespace

PORT(0x80146e08, breakThing, breakThingBroken)
