#include "ported.h"
#include "registry.h"

// 8015dd00  void keepPicture()
//
// Reads what is on the frame being drawn back out of video memory, to the address in the word at 80191318h, with the library's StoreImage. The rectangle is the one at 8011adc4h, 320 by 240 from the left edge, with the y of the frame's drawing environment for its own.
// StoreImage gets the address of a copy of it on the stack.
//
// Side effects: that one's. Returns nothing.

using namespace game;

namespace {

template <s32 which>
void keep() {
    const u32 source = 0x8011adc4;
    const Stack stack(8);
    const Ptr<u16> rectangle{stack.address()};
    for (s32 i = 0; i < 4; i++) rectangle[i] = read<u16>(source + i * 2);
    rectangle[1] = drawnBuffer().area()[which];
    library::storeImage(rectangle.address(), read<u32>(0x80191318));
}

}  // namespace

void game::keepPicture() { keep<1>(); }

namespace {

// Takes the x for the y.
void keepPictureBroken() { keep<0>(); }

}  // namespace

PORT(0x8015dd00, keepPicture, keepPictureBroken)
