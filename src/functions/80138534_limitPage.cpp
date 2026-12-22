#include "projector.h"
#include "registry.h"

// 80138534  void limitPage()
//
// Fills in, for this frame, the primitive that limits drawing to where the pages of the projector are, and the one that takes the limit away (SetDrawArea), 12 bytes each from 801c14a0h and 801c14b8h on. Pages are 320 by 176 at y = 32 when the first picture, the halfword at +2 of the list at the address in the word at 801c15cch, is
// number 1, and 320 by 160 at y = 40 otherwise; everything is 320 by 240. The second frame buffer is 240 further down.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 other>
void limit() {
    const Projector projector = c_projector;
    const Stack stack(8);
    const auto set = [&](Ptr<u8> primitives, s16 y, s16 height) {
        const Ptr<s16> rectangle(stack.address());
        rectangle[0] = 0;
        rectangle[1] = frameBuffer() * 240 + y;
        rectangle[2] = 320;
        rectangle[3] = height;
        library::setDrawArea((primitives + frameBuffer() * 12).address(), stack.address());
    };
    if (read<u16>(projector.pages() + 2) == 1) {
        set(projector.window(), 32, 176);
    } else {
        set(projector.window(), other, 160);
    }
    set(projector.whole(), 0, 240);
}

}  // namespace

void game::limitPage() { limit<40>(); }

namespace {

void limitPageBroken() { limit<41>(); }

}  // namespace

PORT(0x80138534, limitPage, limitPageBroken)
