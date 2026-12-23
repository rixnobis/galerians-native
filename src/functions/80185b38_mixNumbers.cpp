#include "ported.h"
#include "registry.h"

// 80185b38  void mixNumbers()
//
// Four new random numbers in the halfwords at 801e22d8h, 801e22dah, 801e22dch and 801e22deh. The library's rand (8017d610h) gives one, the two bytes of its low half change places, and that is added to the last of the four from the time before. nextNumber (80185bc8h) of the sum is the first; each of the others is nextNumber of that same number from rand plus the one before it.
//
// Side effects: those, and the state of rand. Returns nothing.

using namespace game;

namespace {

template <u32 last>
void mix() {
    const u16 random = call<u32>(0x8017d610);
    const u16 more = random >> 8 | random << 8;
    u16 number = read<u16>(last);
    for (u32 i = 0; i < 4; i++) {
        number = call<u32>(0x80185bc8, u16(more + number));
        write<u16>(0x801e22d8 + i * 2, number);
    }
}

void mixNumbers() { mix<0x801e22de>(); }

// Goes on from the first one.
void mixNumbersBroken() { mix<0x801e22d8>(); }

}  // namespace

PORT(0x80185b38, mixNumbers, mixNumbersBroken)
