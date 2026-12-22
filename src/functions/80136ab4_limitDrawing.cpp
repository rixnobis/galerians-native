#include "ported.h"
#include "registry.h"

// 80136ab4  void limitDrawing(s16 which)
//
// Queues a primitive that says what part of the frame buffer is drawn to, made with the library's SetDrawArea, in entry 8 of the ordering table. Zero is for the window with the items and anything else for the
// screen, so that one goes before and one after what has to stay inside of the window; the table being drawn from its last added to its first, that is the other way around here.
//   the window   x and y from the halfwords at 801c00b4h and 801c00b6h, size from those at 801929ech and 801929eeh
//   the screen   the second of two rectangles in the executable at 8011a7bch, with 0 for y
// To y goes 240 for the second frame buffer, by the word at 801e258ch. The primitives are 12 bytes at 801c0040h, two for each frame buffer, window first.
// The original has a copy of both rectangles on its stack. The library gets the address of one there, so the port takes that much of the guest's stack too.
//
// Side effects: the primitive and the table entry. Returns nothing.

using namespace game;

namespace {

template <s32 lines>
void limit(s16 which) {
    const Ptr<u32> table = orderingTable();
    const u32 buffer = read<u32>(0x801e258c);
    const Stack place(8);
    const Ptr<u16> rectangle{place.address()};
    if (which == 0) {
        rectangle[0] = read<u16>(0x801c00b4);
        rectangle[1] = read<u16>(0x801c00b6) + buffer * lines;
        rectangle[2] = read<u16>(0x801929ec);
        rectangle[3] = read<u16>(0x801929ee);
    } else {
        rectangle[0] = read<u16>(0x8011a7c4);
        rectangle[1] = buffer * lines;
        rectangle[2] = read<u16>(0x8011a7c8);
        rectangle[3] = read<u16>(0x8011a7ca);
    }
    const u32 primitive = 0x801c0040 + buffer * 24 + (which ? 12 : 0);
    library::setDrawArea(primitive, place.address());
    link(primitive, (table + 8).address());
}

}  // namespace

void game::limitDrawing(s16 which) { limit<240>(which); }

namespace {

// Has the second frame buffer 256 lines down.
void limitDrawingBroken(s16 which) { limit<256>(which); }

}  // namespace

PORT(0x80136ab4, limitDrawing, limitDrawingBroken)
