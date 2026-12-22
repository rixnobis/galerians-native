#include "ported.h"
#include "registry.h"

// 80127b00  void playOpening()
//
// Plays movies 65, 6 and 7, one after the other: playMovie65 (80127880h), playMovie6 (80127818h), and playMovie (80133b8ch) with nothing drawn over it. Then 320 by 480 pixels from (0, 0) on are made black, with ClearImage and the rectangle in the four halfwords at 8011a578h, and it waits for that.
//
// Side effects: those. The rectangle is on its own stack. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 last>
void play() {
    const Stack stack(16);
    const u32 rectangle = stack.address();
    for (u32 k = 0; k < 8; k += 2) write<u16>(rectangle + k, read<u16>(0x8011a578 + k));
    playMovie65();
    playMovie6();
    playMovie(last, 0);
    library::clearImage(rectangle, 0, 0, 0);
    library::drawSync(0);
}

void playOpening() { play<7>(); }

// Another one at the end.
void playOpeningBroken() { play<8>(); }

}  // namespace

PORT(0x80127b00, playOpening, playOpeningBroken)
