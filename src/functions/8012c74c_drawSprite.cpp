#include "ported.h"
#include "registry.h"

// 8012c74c  int drawSprite(const Sprite* sprite)
//
// Queues a textured rectangle of any size for the GPU. Sprite is:
//   +00h     address of the ordering table entry to hang it on
//   +04h     x and y, halfwords             +08h, +0ah  u and v, the low bytes of halfwords by the spacing
//   +0ch     width and height, halfwords    +10h        three colour bytes
//   +14h     palette halfword               +16h        texture page halfword
// It takes 20 bytes with allocateFromEnd (8012b784h) for the rectangle, command 64h, so opaque and shaded by the colour, then 8 for a
// texture page command, E1h, whose value keeps bits 0-4, 7, 8 and 11 of the halfword: the two for the kind of transparency, 5 and 6, are dropped.
// The page is linked second, in front of the rectangle, so the GPU gets it first.
// Always returns 0.
//
// Side effects: all 28 bytes of the two primitives, the entry, and what allocateFromEnd changes.

using namespace game;

namespace {

struct Description : View {
    FIELD(u32, entry, 0x00)
    FIELD(u16, x, 0x04)
    FIELD(u16, y, 0x06)
    FIELD(u8, u, 0x08)
    FIELD(u8, v, 0x0a)
    FIELD(u16, width, 0x0c)
    FIELD(u16, height, 0x0e)
    FIELD_ARRAY(u8, colour, 0x10)
    FIELD(u16, palette, 0x14)
    FIELD(u16, page, 0x16)
    Sprite value() const {
        return {entry(), x(), y(), u(), v(), width(), height(), {colour()[0], colour()[1], colour()[2]}, palette(), page()};
    }
};

template <u32 pageMask>
void queue(const Sprite& sprite) {
    const u32 rectangle = allocateFromEnd(20);
    write<u8>(rectangle + 3, 4);
    for (u32 i = 0; i < 3; i++) write<u8>(rectangle + 4 + i, sprite.colour[i]);
    write<u8>(rectangle + 7, 0x64);
    write<u16>(rectangle + 8, sprite.x);
    write<u16>(rectangle + 10, sprite.y);
    write<u8>(rectangle + 12, sprite.u);
    write<u8>(rectangle + 13, sprite.v);
    write<u16>(rectangle + 14, sprite.palette);
    write<u16>(rectangle + 16, sprite.width);
    write<u16>(rectangle + 18, sprite.height);
    link(rectangle, sprite.entry);
    const u32 page = allocateFromEnd(8);
    write<u8>(page + 3, 1);
    write<u32>(page + 4, 0xe1000000 | (sprite.page & pageMask));
    link(page, sprite.entry);
}

}  // namespace

void game::queueSprite(const Sprite& sprite) { queue<0x99f>(sprite); }

namespace {

s32 drawSprite(Ptr<u32> sprite) {
    queueSprite(Description{{sprite.address()}}.value());
    return 0;
}

// Lets the transparency bits through.
s32 drawSpriteBroken(Ptr<u32> sprite) {
    queue<0x9ff>(Description{{sprite.address()}}.value());
    return 0;
}

}  // namespace

PORT(0x8012c74c, drawSprite, drawSpriteBroken)
