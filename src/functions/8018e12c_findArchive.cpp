#include "ported.h"
#include "registry.h"

// 8018e12c  void findArchive(u32 archive)
//
// Looks an archive up on the disc by its name, which is at +4 of it, with CdSearchFile (80174dc0h), again and again until it is found. The word at +100 gets where it begins, in sectors, by CdPosToInt (801775d4h), the one at +104, how far it has been read, 0, and the one at +88 -1.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 none>
void find(u32 archive) {
    const Stack file(24);
    while (!library::searchFile(file.address(), archive + 4)) {}
    write<s32>(archive + 88, none);
    write<u32>(archive + 100, call<u32>(0x801775d4, file.address()));
    write<u32>(archive + 104, 0);
}

void findArchive(u32 archive) { find<-1>(archive); }
void findArchiveBroken(u32 archive) { find<0>(archive); }

}  // namespace

PORT(0x8018e12c, findArchive, findArchiveBroken)
