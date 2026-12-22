#include "ported.h"
#include "registry.h"

// 801269c8  void startPart(Scene* scene)
//
// Loads what stays for a whole part of the game. The word at +0 of the scene, the part, becomes the halfword at 801912dah, which setNextPart (801266fch) sets, and the word at 801912c4h zero. Then startSound (8012eba0h), closeBanks (8012ed4ch), loadPlayersSounds (80131224h) with the scene and three zeros, so by the part, clearBlocks
// (8013a038h), clearEntries (8012c8a4h), loadShadows (801499d4h) by way of the address in the word at 80191318h, and loadTexts (80129c28h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 value>
void start(u32 scene) {
    write<u32>(0x801912c4, value);
    write<s32>(scene, read<s16>(0x801912da));
    startSound();
    closeBanks();
    loadPlayersSounds(scene, 0, 0, 0);
    clearBlocks();
    clearEntries();
    loadShadows(read<u32>(0x80191318));
    loadTexts(Ptr<u32>(scene));
}

}  // namespace

void game::startPart(u32 scene) { start<0>(scene); }

namespace {

void startPartBroken(u32 scene) { start<1>(scene); }

}  // namespace

PORT(0x801269c8, startPart, startPartBroken)
