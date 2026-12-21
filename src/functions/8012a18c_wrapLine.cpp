#include "registry.h"

// 8012a18c  void wrapLine()
//
// Word wrap for the text being laid out. One structure at 801afec0h:
//   +06h s16  line width             +10h u16  number of items         +12h u16  x where the next item would go
//   +14h u16  y of the current line  +20h s16  item to break before    +28h      address of the items
// An item is 8 bytes: a kind at +0, a halfword at +2 that is only copied, x at +4, y at +6.
// Does nothing unless x is over the line width (the width is read signed, x unsigned). Otherwise, from the last item down to the one to
// break before, each item goes down 15 and left by the x of that first one, and is then copied to the slot after its own. That leaves a hole at the break,
// whose kind becomes 1; the other three halfwords there stay those of the first item moved. The count goes up by one, y by 15, and x down by the same
// amount as the items. There has to be room for one more item: it is not checked. With nothing to move only the hole is written, over
// whatever is there.
//
// Side effects: the items and three halfwords of the structure. Returns nothing.

using namespace guest;

namespace {

struct Item : View {
    static constexpr u32 c_size = 8;
    FIELD(u16, kind, 0)
    FIELD(u16, other, 2)
    FIELD(u16, x, 4)
    FIELD(u16, y, 6)
    FIELD_ARRAY(u16, halves, 0)
};

struct Layout : View {
    FIELD(s16, width, 0x06)
    FIELD(u16, count, 0x10)
    FIELD(u16, x, 0x12)
    FIELD(u16, y, 0x14)
    FIELD(s16, breakAt, 0x20)
    FIELD_PTR(Item, items, 0x28)
};

constexpr u32 LINE_HEIGHT = 15, NEW_LINE = 1;

template <bool moves>
void wrap() {
    const Layout layout{{0x801afec0}};
    if (layout.width() >= s32(layout.x())) return;
    const s32 first = layout.breakAt();
    const Ptr<Item> items = layout.items();
    const u16 left = items[first].x();
    for (s32 i = layout.count() - 1; i >= first; i--) {
        const Item item = items[i], next = items[i + 1];
        item.y() += LINE_HEIGHT;
        if (moves) item.x() -= left;
        for (u32 half = 0; half < 4; half++) next.halves()[half] = u16(item.halves()[half]);
    }
    items[first].kind() = NEW_LINE;
    layout.count() += 1;
    layout.y() += LINE_HEIGHT;
    layout.x() -= left;
}

void wrapLine() { wrap<true>(); }

// Moves the items down without bringing them back to the left.
void wrapLineBroken() { wrap<false>(); }

}  // namespace

PORT(0x8012a18c, wrapLine, wrapLineBroken)
