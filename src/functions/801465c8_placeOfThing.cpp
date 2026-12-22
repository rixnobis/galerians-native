#include "ported.h"
#include "registry.h"

// 801465c8  void placeOfThing(s16 which, u16* x, u16* y, u16* z)
//
// Where a thing is, one of those at 801c7ac0h, 2584 bytes each: the low halves of the three words at +9cch go to the three addresses. putThing (80146570h) puts it there in 4096ths, so what this gives isn't the number that one took.
//
// Side effects: those halfwords. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 half>
void place(s16 which, Ptr<u16> x, Ptr<u16> y, Ptr<u16> z) {
    const u32 words = c_things[which].base + 0x9cc + half;
    *x = read<u16>(words);
    *y = read<u16>(words + 4);
    *z = read<u16>(words + 8);
}

void placeOfThing(s16 which, Ptr<u16> x, Ptr<u16> y, Ptr<u16> z) { place<0>(which, x, y, z); }

// The high halves.
void placeOfThingBroken(s16 which, Ptr<u16> x, Ptr<u16> y, Ptr<u16> z) { place<2>(which, x, y, z); }

}  // namespace

PORT(0x801465c8, placeOfThing, placeOfThingBroken)
