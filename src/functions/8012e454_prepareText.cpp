#include "ported.h"
#include "registry.h"

// 8012e454  void prepareText()
//
// Gets everything ready for the text of queueText (8012e6d4h), which flushQueue (8012e584h) draws. Starts with the first of the two queues at 801bc8e0h: the halfword at 8019182eh is 0 and the word at 801bc8dch its address. Reads file 23 of the archive at 801ace30h, the letters by that, to the address in the word at 80191310h (loadFile, 8011c1a4h), and uploads it with
// uploadPictureAsIs (80128c0ch), palette 7fc0h and 256 colours. The page that returns goes to the halfword at 801bc8d8h.
// All 600 slots of the queues, 20 bytes each, become textured rectangles that don't blend and aren't shaded, and each queue gets its drawing mode, 12 bytes from 80191830h on, with that page and dithering. At last the halfword at 8019182ch goes up by one: from then on the others do something.
//
// Side effects: those, and the library's. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 slots>
void prepare() {
    write<u16>(0x8019182e, 0);
    write<u32>(0x801bc8dc, 0x801bc8e0);
    loadFile(0x801ace30, 23, read<u32>(0x80191310));
    write<u16>(0x801bc8d8, uploadPictureAsIs(read<u32>(0x80191310), 0x7fc0, 256, 0));
    for (u32 queue = 0; queue < 2; queue++) {
        for (s32 i = 0; i < slots; i++) {
            const u32 slot = 0x801bc8e0 + queue * 6000 + i * 20;
            library::setSprite(slot);
            library::setSemiTrans(slot, 0);
            library::setShadeTexture(slot, 1);
        }
        library::setDrawMode(0x80191830 + queue * 12, 0, 1, read<u16>(0x801bc8d8), 0);
    }
    write<u16>(0x8019182c, read<u16>(0x8019182c) + 1);
}

}  // namespace

void game::prepareText() { prepare<300>(); }

namespace {

// Misses the last slot of both.
void prepareTextBroken() { prepare<299>(); }

}  // namespace

PORT(0x8012e454, prepareText, prepareTextBroken)
