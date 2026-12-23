#include "ported.h"
#include "registry.h"

// 8018e3dc  void closeArchive(u32 archive)
//
// Gives the memory of an archive's table of files back to the heap (801856dch), when the word at +84, its address, isn't 0, which it is afterwards.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool forget>
void close(u32 archive) {
    Ref<u32> table(archive + 84);
    if (!table) return;
    library::release(table);
    if (forget) table = 0;
}

void closeArchive(u32 archive) { close<true>(archive); }

// Still has it afterwards.
void closeArchiveBroken(u32 archive) { close<false>(archive); }

}  // namespace

PORT(0x8018e3dc, closeArchive, closeArchiveBroken)
