#include "ported.h"
#include "registry.h"

// 801206e8  s32 queueWide(u32* sprites, u32* packets, u32* entry, u16 palette, const Wide* picture)
//
// Queues a picture with 256 colours on an entry of the ordering table, as one textured rectangle or, when it is wider than 256 texels, which is as far as one reaches, as two. The picture has seven halfwords: its texture page, x, y and width in words of video memory, and height, so as pictureInfo leaves them (uploadPictureAsIs, 80128c0ch), and the x and y
// where it goes on the screen. Each word is two texels.
// The rectangles are 20 bytes each from the first argument on, prepared already (prepareTiles, 80120620h): one for each of the two frames in turn, by the word at 801e258ch, and then the second halves likewise. In front of each goes a packet of 12 bytes, from the second argument on in the same order, that SetDrawMode fills in with the texture page: the
// picture's own, or for the second half the one 128 words further right. u is twice the x modulo 64 and v the low byte of y. The first is linked before its packet, so that the packet is drawn first.
// Returns how many there are, 1 or 2.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 widest>
s32 queue(u32 sprites, u32 packets, u32 entry, u16 palette, u32 picture) {
    const auto field = [&](u32 offset) { return read<s16>(picture + offset); };
    const s32 buffer = read<u32>(0x801e258c);
    const s32 width = field(6) * 2;
    const s32 pieces = width > widest ? 2 : 1;
    for (s32 i = 0; i < pieces; i++) {
        const u32 sprite = sprites + buffer * 20 + i * 40, packet = packets + buffer * 12 + i * 24;
        write<u16>(sprite + 14, palette);
        const u16 page = i ? library::texturePage(1, 0, field(2) + 128, field(4)) : u16(field(0));
        library::setDrawMode(packet, 0, 1, page, 0);
        write<u16>(sprite + 8, field(10) + i * 256);
        write<u16>(sprite + 10, field(12));
        write<u8>(sprite + 12, field(2) % 64 * 2);
        write<u8>(sprite + 13, field(4));
        write<u16>(sprite + 16, i ? width - 256 : pieces == 2 ? 256 : width);
        write<u16>(sprite + 18, field(8));
        link(sprite, entry);
        link(packet, entry);
    }
    return pieces;
}

s32 queueWide(u32 sprites, u32 packets, u32 entry, u32 palette, u32 picture) { return queue<256>(sprites, packets, entry, palette, picture); }

// Splits one of exactly 256 too.
s32 queueWideBroken(u32 sprites, u32 packets, u32 entry, u32 palette, u32 picture) { return queue<255>(sprites, packets, entry, palette, picture); }

}  // namespace

PORT(0x801206e8, queueWide, queueWideBroken)
