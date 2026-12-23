#include "ported.h"
#include "registry.h"

// 8018e174  void readSectors(u32 archive, u32 to, s32 count)
//
// Reads sectors of an archive to memory and waits until they are there. Begins at the sector in the word at +100 plus the one at +104 of the archive. CdIntToPos (801774d0h) makes that a place, and then CdControl (8017345ch) gets CdlSetloc with it, CdRead (80175e30h) the count, the address and mode 80h, which is double speed, and CdReadSync(0, 0) (80175fcch) waits. When that says -1 all but the
// first is done again.
//
// Side effects: those of the library. Returns nothing.

using namespace game;

namespace {

template <u32 mode>
void readThere(u32 archive, u32 to, s32 count) {
    const Stack place(4);
    call(0x801774d0, read<u32>(archive + 100) + read<u32>(archive + 104), place.address());
    do {
        library::cdControl(2, place.address(), 0);
        call(0x80175e30, count, to, mode);
    } while (call<s32>(0x80175fcc, 0, 0) == -1);
}

void readSectors(u32 archive, u32 to, s32 count) { readThere<0x80>(archive, to, count); }

// At single speed.
void readSectorsBroken(u32 archive, u32 to, s32 count) { readThere<0>(archive, to, count); }

}  // namespace

PORT(0x8018e174, readSectors, readSectorsBroken)
