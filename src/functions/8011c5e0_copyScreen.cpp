#include "ported.h"
#include "registry.h"

// 8011c5e0  void copyScreen(s16 x, s16 y)
//
// Has the picture in the frame buffer being drawn copied to a place in video memory, with MoveImage. The rectangle is the four halfwords at 8011a0dch, but for its y, which is the one of the drawing environment, the halfword at +2 of what the word at 801eb578h points at.
//
// Side effects: the library's. The rectangle is on its own stack. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 offset>
void copy(s16 x, s16 y) {
    const Stack stack(16);
    const u32 rectangle = stack.address();
    for (u32 k = 0; k < 8; k += 2) write<u16>(rectangle + k, read<u16>(0x8011a0dc + k));
    write<u16>(rectangle + 2, read<u16>(read<u32>(0x801eb578) + offset));
    call(0x80179088, rectangle, x, y);
}

void copyScreen(s16 x, s16 y) { copy<2>(x, y); }

// Takes the wrong one.
void copyScreenBroken(s16 x, s16 y) { copy<4>(x, y); }

}  // namespace

PORT(0x8011c5e0, copyScreen, copyScreenBroken)
