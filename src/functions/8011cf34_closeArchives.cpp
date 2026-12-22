#include "boot.h"
#include "registry.h"

// 8011cf34  void closeArchives()
//
// Lets go of the streams (dropStreams, 801654f0h) and of what openArchives (8011ce48h) opened: the library's 8018e3dch for the archive at 801ad140h, MODULE.BIN, and then for those in a list, 8 bytes for each, of which the first word is where the archive is. When the word at 80193e08h is zero it is the list at 80190e0ch, with ten, and else the one at 80190e5ch, with seven.
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. The sessions that change the disc, 117, 126 and 158 to 161, did.

using namespace game;

namespace {

template <s32 less>
void close() {
    dropStreams();
    call(0x8018e3dc, 0x801ad140u);
    const bool few = read<u32>(0x80193e08);
    for (s32 i = 0; i < (few ? 7 : 10) - less; i++) call(0x8018e3dc, read<u32>((few ? 0x80190e5c : 0x80190e0c) + i * 8));
}

void closeArchives() { close<0>(); }

// Leaves the last one open.
void closeArchivesBroken() { close<1>(); }

}  // namespace

PORT(0x8011cf34, closeArchives, closeArchivesBroken)
