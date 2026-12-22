// The icons of the item windows: drawItems (80136328h) and drawOthers (801366e0h) build them with the same code, inlined four times.
#pragma once

#include "ported.h"

namespace game {

struct Icon {
    u16 x, y;
    u8 u, v;
    u16 palette;
};

// Puts a primitive in front of the ones a table entry already has.
inline void link(u32 table, u32 primitive) {
    write<u32>(primitive, (read<u32>(primitive) & 0xff000000) | (read<u32>(table) & 0xffffff));
    write<u32>(table, (read<u32>(table) & 0xff000000) | (primitive & 0xffffff));
}

// An icon has 64 bytes: a sprite of 20 for each of the two frame buffers, then at +28h a primitive of 12 for each, that says which texture page the sprite uses. Those are only linked here.
// The shade is 128 for the chosen one when its window is the one in use, and else 48 less 8 for each place between them, not under 0.
inline void queueIcon(u32 table, u32 icon, const Icon& what, s32 fromChosen, bool inUse) {
    const u32 buffer = read<u32>(0x801e258c);
    const u32 sprite = icon + buffer * 20, page = icon + 0x28 + buffer * 12;
    write<u16>(sprite + 0xe, what.palette);
    write<u16>(sprite + 8, what.x);
    write<u16>(sprite + 0xa, what.y);
    write<u8>(sprite + 0xc, what.u);
    write<u8>(sprite + 0xd, what.v);
    write<u16>(sprite + 0x10, 32);
    write<u16>(sprite + 0x12, 32);
    const s16 dimmed = 48 - 8 * (fromChosen < 0 ? -fromChosen : fromChosen);
    const u8 shade = fromChosen == 0 && inUse ? 128 : dimmed < 0 ? 0 : dimmed;
    for (s32 i = 0; i < 3; i++) write<u8>(sprite + 4 + i, shade);
    link(table, sprite);
    link(table, page);
}

// Entry 8 of the table the word at 801eb578h leads to.
inline u32 iconTable() { return read<u32>(read<u32>(0x801eb578) + 0x70) + 32; }

}  // namespace game
