#include "ported.h"
#include "registry.h"

// 8012c4f0  void drawParts(const Group* group, u32* entry)
//
// Queues a picture made of parts, each a textured rectangle like those of drawSprite (8012c74ch), on an ordering table entry. The group is:
//   +00h word  nothing is drawn when it is zero       +04h s16  number of parts, nothing is drawn for zero
//   +08h, +0ah s16  where the picture goes            +0ch  three colour bytes, for all of it
//   +14h  address of the parts, 24 bytes each         +18h  address of a pool of positions
// and a part:
//   +00h u16  offset in bytes, in the pool, of its x and y, two signed halfwords relative to the picture
//   +08h, +0ah  width, height      +0eh  palette      +12h  texture page      +14h, +16h  u and v, low bytes of halfwords
// The rectangles take 20 bytes each from allocateFromEnd (8012b784h) and the page commands 8. Parts are linked in the order they come, so they are
// drawn from the last to the first. A page command goes in front of each run of parts with the same page: it is made when a
// part with another page turns up, and after the last one. A run of page zero doesn't get its command when another run follows. The bits for the
// kind of transparency are dropped from the page, as in drawSprite.
// A negative number of parts gives one page command for page 0 and nothing else.
//
// Side effects: the primitives, the entry, what allocateFromEnd changes. Returns nothing.

using namespace game;

namespace {

struct Piece : View {
    static constexpr u32 c_size = 24;
    FIELD(u16, position, 0x00)
    FIELD(u16, width, 0x08)
    FIELD(u16, height, 0x0a)
    FIELD(u16, palette, 0x0e)
    FIELD(u16, page, 0x12)
    FIELD(u8, u, 0x14)
    FIELD(u8, v, 0x16)
};

struct Group : View {
    static constexpr u32 c_size = 0x1c;
    FIELD(u32, shown, 0x00)
    FIELD(s16, count, 0x04)
    FIELD(s16, x, 0x08)
    FIELD(s16, y, 0x0a)
    FIELD_ARRAY(u8, colour, 0x0c)
    FIELD_PTR(Piece, parts, 0x14)
    FIELD(u32, positions, 0x18)
};

void setPage(u16 page, u32 entry) {
    const u32 command = allocateFromEnd(8);
    write<u8>(command + 3, 1);
    write<u32>(command + 4, 0xe1000000 | (page & 0x99f));
    link(command, entry);
}

template <bool everyRun>
void draw(Ptr<Group> pointer, u32 entry) {
    const Group group = *pointer;
    const s32 count = group.count();
    if (!group.shown() || !count) return;
    const Ptr<Piece> parts = group.parts();
    const u32 positions = group.positions();
    u16 page = 0;
    for (s32 i = 0; i < count; i++) {
        const Piece part = parts[i];
        const u32 rectangle = allocateFromEnd(20);
        write<u8>(rectangle + 3, 4);
        for (u32 channel = 0; channel < 3; channel++) write<u8>(rectangle + 4 + channel, group.colour()[channel]);
        write<u8>(rectangle + 7, 0x64);
        const u32 position = positions + part.position();
        write<u16>(rectangle + 8, read<s16>(position) + group.x());
        write<u16>(rectangle + 10, read<s16>(position + 2) + group.y());
        write<u8>(rectangle + 12, part.u());
        write<u8>(rectangle + 13, part.v());
        write<u16>(rectangle + 14, part.palette());
        write<u16>(rectangle + 16, part.width());
        write<u16>(rectangle + 18, part.height());
        if (everyRun && page && part.page() != page) setPage(page, entry);
        page = part.page();
        link(rectangle, entry);
    }
    setPage(page, entry);
}

}  // namespace

void game::drawParts(u32 group, u32 entry) { draw<true>(Ptr<Group>(group), entry); }

namespace {

// Only sets the page of the last run.
void drawPartsBroken(u32 group, u32 entry) { draw<false>(Ptr<Group>(group), entry); }

}  // namespace

PORT(0x8012c4f0, drawParts, drawPartsBroken)
