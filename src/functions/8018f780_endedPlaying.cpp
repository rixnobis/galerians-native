#include "ported.h"
#include "registry.h"

// 8018f780  void endedPlaying(s32 how)
//
// What is called when the commands that end the sound from the disc are through: the state in the word at 801eb6c8h becomes 1, and the words at 801acb68h and 801acb7ch 0. With 0 or 2 the word at 801acb80h becomes 1.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 second>
void ended(s32 how) {
    if (how == 0 || how == second) write<u32>(0x801acb80, 1);
    write<u32>(0x801acb68, 0);
    write<u32>(0x801acb7c, 0);
    write<u32>(0x801eb6c8, 1);
}

void endedPlaying(s32 how) { ended<2>(how); }
void endedPlayingBroken(s32 how) { ended<1>(how); }

}  // namespace

PORT(0x8018f780, endedPlaying, endedPlayingBroken)
