#include "ported.h"
#include "registry.h"

// 801278e8  void queueFullPicture(s16 page)
//
// Puts a picture that fills the screen, 320 by 240, into the entry 4595 of the ordering table: two sprites, 20 bytes each, from 801afe20h on for each of the two frame buffers, with a drawing mode, 12 bytes, in front of each, from 801afe70h on.
// The first is 256 wide, at x 0, from the texture page given, and the second 64, at 256, from the page for 256 colours at (448, 0). Both have palette 31040.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u16 width>
void queue(s16 page) {
    const Ptr<u32> table{read<u32>(read<u32>(0x801eb578) + 0x70)};
    for (u32 i = 0; i < 2; i++) {
        const u32 buffer = read<u32>(0x801e258c), sprite = 0x801afe20 + buffer * 40 + i * 20, mode = 0x801afe70 + buffer * 24 + i * 12;
        write<u16>(sprite + 14, 31040);
        write<u16>(sprite + 8, i ? 256 : 0);
        write<u16>(sprite + 10, 0);
        write<u8>(sprite + 12, 0);
        write<u8>(sprite + 13, 0);
        write<u16>(sprite + 16, i ? width : 256);
        write<u16>(sprite + 18, 240);
        library::setDrawMode(mode, 0, 1, i ? library::texturePage(1, 0, 448, 0) : u16(page), 0);
        const u32 entry = table.address() + 4595 * 4;
        link(sprite, entry);
        link(mode, entry);
    }
}

}  // namespace

void game::queueFullPicture(s16 page) { queue<64>(page); }

namespace {

// Not as wide.
void queueFullPictureBroken(s16 page) { queue<63>(page); }

}  // namespace

PORT(0x801278e8, queueFullPicture, queueFullPictureBroken)
