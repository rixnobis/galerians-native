#include "ported.h"
#include "registry.h"

// 80127880  void playMovie65()
//
// Has both frame buffers black, with ClearImage and the rectangle in the four halfwords at 8011a570h, waits for that, and plays movie 65 (playMovie, 80133b8ch), with nothing drawn over it.
//
// Side effects: those. The rectangle is on its own stack. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 number>
void play() {
    const Stack stack(16);
    const u32 rectangle = stack.address();
    for (u32 k = 0; k < 8; k += 2) write<u16>(rectangle + k, read<u16>(0x8011a570 + k));
    library::clearImage(rectangle, 0, 0, 0);
    library::drawSync(0);
    playMovie(number, 0);
}

}  // namespace

void game::playMovie65() { play<65>(); }

namespace {

// The next one.
void playMovie65Broken() { play<66>(); }

}  // namespace

PORT(0x80127880, playMovie65, playMovie65Broken)
