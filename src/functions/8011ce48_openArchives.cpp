#include "boot.h"
#include "registry.h"

// 8011ce48  void openArchives()
//
// Opens the archives the game reads its files from, and closeArchives (8011cf34h) lets go of them. The library's 8018e0d8h gets 1 when the word at 80193e00h is zero, and else 0, and 8018e2c4h opens MODULE.BIN, the name at 8011a158h, as the archive at 801ad140h. Then the same with the word at 80193e04h for the others, which are in a list with two words for each, where the archive is and its name: when the word at 80193e08h is zero the list at 80190e0ch, with ten, and else the one at 80190e5ch, with seven.
// In the end openStreams (80165528h).
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. The sessions that change the disc, 117, 126 and 158 to 161, did.

using namespace game;

namespace {

template <s32 less>
void open() {
    call(0x8018e0d8, u32(!read<u32>(0x80193e00)));
    call(0x8018e2c4, 0x801ad140u, 0x8011a158u);
    call(0x8018e0d8, u32(!read<u32>(0x80193e04)));
    const bool few = read<u32>(0x80193e08);
    for (s32 i = 0; i < (few ? 7 : 10) - less; i++) {
        const u32 entry = (few ? 0x80190e5c : 0x80190e0c) + i * 8;
        call(0x8018e2c4, read<u32>(entry), read<u32>(entry + 4));
    }
    openStreams();
}

}  // namespace

void game::openArchives() { open<0>(); }

namespace {

// One less.
void openArchivesBroken() { open<1>(); }

}  // namespace

PORT(0x8011ce48, openArchives, openArchivesBroken)
