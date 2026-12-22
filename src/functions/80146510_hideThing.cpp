#include "ported.h"
#include "registry.h"

// 80146510  void hideThing(s16 which, s16 shown)
//
// Clears bit 15 of the halfword at +0a0ah of one of the things at 801c7ac0h, 2584 bytes each, when the second argument isn't zero, and sets it when it is. With it showThing (80146aa8h) places the thing but doesn't draw it. The number isn't checked.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <u16 bit>
void hide(s16 which, s16 shown) {
    const u32 at = (c_things + which).address() + 0xa0a;
    write<u16>(at, shown ? read<u16>(at) & 0x7fff : read<u16>(at) | bit);
}

void hideThing(s16 which, s16 shown) { hide<0x8000>(which, shown); }

// Another bit.
void hideThingBroken(s16 which, s16 shown) { hide<0x4000>(which, shown); }

}  // namespace

PORT(0x80146510, hideThing, hideThingBroken)
