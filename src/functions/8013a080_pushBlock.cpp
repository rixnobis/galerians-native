#include "ported.h"
#include "registry.h"

// 8013a080  s32 pushBlock(u32 start)
//
// Adds a block of memory to the list clearBlocks (8013a038h) empties, from the start to where the one before starts, the word at 80192f68h: they are given out from the end down. The record gets that end at +0,
// the start at +4 and the size at +8, and the start becomes the new end.
// Returns 1, or 0 without doing anything when the start is above the word at 80191318h or there are nine already. So nothing checks for running into the other end; the one that is checked is the upper one.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 most>
s32 push(u32 start) {
    if (read<u32>(0x80191318) < start) return 0;
    const s16 count = read<s16>(0x801c16e4);
    if (count >= most) return 0;
    const u32 record = 0x801c16e8 + count * 12, end = read<u32>(0x80192f68);
    write<u32>(record + 4, start);
    write<u32>(0x80192f68, start);
    write<u16>(0x801c16e4, count + 1);
    write<u32>(record, end);
    write<u32>(record + 8, end - start);
    return 1;
}

}  // namespace

s32 game::pushBlock(u32 start) { return push<9>(start); }

namespace {

// Stops one early.
s32 pushBlockBroken(u32 start) { return push<8>(start); }

}  // namespace

PORT(0x8013a080, pushBlock, pushBlockBroken)
