#include "ported.h"
#include "registry.h"

// 8018e604  s32 sizeOfFile(u32 archive, u32 number)
//
// How much room a file of an archive takes, in whole sectors: 2048 times the number of them from the archive's table, whose address is at +84. By the word at +0 that is the second halfword of the 4 bytes for the file, from +4 on, or of the 8 bytes, from +8 on. See findSectors (8018e718h) and findBytes (8018e788h).
//
// Side effects: none.

using namespace game;

namespace {

template <u32 sector>
s32 size(u32 archive, u32 number) {
    const u32 table = read<u32>(archive + 84);
    return read<u16>(read<u32>(archive) ? table + 10 + number * 8 : table + 6 + number * 4) * sector;
}

s32 sizeOfFile(u32 archive, u32 number) { return size<2048>(archive, number); }
s32 sizeOfFileBroken(u32 archive, u32 number) { return size<2336>(archive, number); }

}  // namespace

PORT(0x8018e604, sizeOfFile, sizeOfFileBroken)
