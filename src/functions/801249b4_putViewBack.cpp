#include "ported.h"
#include "registry.h"

// 801249b4  void putViewBack()
//
// Points the camera where the zone has it, with setCamera (8012391ch), and puts the pieces of the picture that are drawn over the actors where they belong: raiseView (80124890h) by nothing, but it leaves the halfword at 801adc86h alone.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s16 wide>
void put() {
    setCamera();
    for (u32 i = 0; i < 18; i++) {
        const u32 from = 0x801ae184 + i * 4;
        for (u32 buffer = 0; buffer < 2; buffer++) {
            const u32 piece = 0x801adc98 + i * 20 + buffer * 360;
            if (read<s16>(from) >= wide) write<u16>(from, read<u16>(from) - 320);
            write<u16>(piece + 8, read<u16>(from));
            write<u16>(piece + 10, read<u16>(from + 2));
        }
    }
}

void putViewBack() { put<320>(); }

// Leaves an x of exactly 320.
void putViewBackBroken() { put<321>(); }

}  // namespace

PORT(0x801249b4, putViewBack, putViewBackBroken)
