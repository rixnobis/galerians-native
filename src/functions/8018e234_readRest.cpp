#include "ported.h"
#include "registry.h"

// 8018e234  void readRest(u32 archive, u32 to, u32 sector, s32 size)
//
// Copies something that begins in a sector that has been read already, and goes on in the ones behind it. The BIOS copies up to 2048 bytes from the third argument to the second (8018ea20h), and while that wasn't all, readOn (8018e1f4h) reads the next sector of the archive over the one before.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 whole>
void readAll(u32 archive, u32 to, u32 sector, s32 size) {
    for (;;) {
        const s32 part = size > whole ? whole : size;
        call(0x8018ea20, sector, to, part);
        size -= part;
        if (!size) return;
        to += part;
        call(0x8018e1f4, archive, sector, 1);
    }
}

void readRest(u32 archive, u32 to, u32 sector, s32 size) { readAll<2048>(archive, to, sector, size); }

// A little less of each sector.
void readRestBroken(u32 archive, u32 to, u32 sector, s32 size) { readAll<2044>(archive, to, sector, size); }

}  // namespace

PORT(0x8018e234, readRest, readRestBroken)
