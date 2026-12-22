#include "ported.h"
#include "registry.h"

// 8012016c  void goToPart(Scene* scene, s16 part)
//
// Ends the part of the game being played, by bit 3 of the word at +0ae8h of the scene (see runPlay, 80126cf0h), and has setNextPart (801266fch) note the next one, unless it is the one being played, the word at +0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 bit>
void go(u32 scene, s16 part) {
    if (read<s32>(scene) == part) return;
    setNextPart(part);
    write<u32>(scene + 0xae8, read<u32>(scene + 0xae8) | bit);
}

void goToPart(u32 scene, s16 part) { go<8>(scene, part); }

// Ends the place only.
void goToPartBroken(u32 scene, s16 part) { go<2>(scene, part); }

}  // namespace

PORT(0x8012016c, goToPart, goToPartBroken)
