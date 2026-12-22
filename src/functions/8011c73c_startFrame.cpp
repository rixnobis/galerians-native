#include "ported.h"
#include "registry.h"

// 8011c73c  void startFrame(u32 colour)
//
// Starts the next frame: the other one of the two environments at 801ac9b8h, 120 bytes each, becomes the one to build, in the word at 801eb578h, and the word at 801e258ch, the number of it, goes from 0 to 1 or from anything else to 0. Its ordering table of 4596 entries is cleared, by the library's
// ClearOTagR, and the allocator goes to the buffer of the same number (selectBuffer, 8012b740h). The low three bytes of the argument become the background, red lowest.
//
// Side effects: those, and the DMA channel the library clears the table with. Returns nothing.

using namespace game;

namespace {

template <s32 entries>
void start(u32 colour) {
    const u32 first = 0x801ac9b8;
    const u32 next = drawnBuffer().base == first ? first + 120 : first;
    const u32 table = Buffer{next}.table();
    write<u32>(0x801eb578, next);
    write<u32>(0x801e258c, read<u32>(0x801e258c) == 0);
    library::clearTable(table, entries);
    selectBuffer(read<u32>(0x801e258c));
    drawnBuffer().background()[0] = colour;
    drawnBuffer().background()[1] = colour >> 8;
    drawnBuffer().background()[2] = colour >> 16;
}

}  // namespace

void game::startFrame(u32 colour) { start<4596>(colour); }

namespace {

void startFrameBroken(u32 colour) { start<4595>(colour); }

}  // namespace

PORT(0x8011c73c, startFrame, startFrameBroken)
