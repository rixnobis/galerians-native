#include "ported.h"
#include "registry.h"

// 8015dd64  void restorePicture()
//
// Puts the picture keepPicture (8015dd00h) read, at the address in the word at 80191318h, back into video memory, with upload (80165eech): not where it was, but to the rectangle at 8011adcch, 320 by 240 at (320, 0).
// upload gets the address of a copy of that on the stack.
//
// Side effects: that one's. Returns nothing.

using namespace game;

namespace {

template <u32 from>
void restore() {
    const Stack stack(8);
    const Ptr<u16> rectangle{stack.address()};
    for (s32 i = 0; i < 4; i++) rectangle[i] = read<u16>(from + i * 2);
    upload(rectangle.address(), read<u32>(0x80191318));
}

}  // namespace

void game::restorePicture() { restore<0x8011adcc>(); }

namespace {

// Takes the rectangle before it.
void restorePictureBroken() { restore<0x8011adc4>(); }

}  // namespace

PORT(0x8015dd64, restorePicture, restorePictureBroken)
