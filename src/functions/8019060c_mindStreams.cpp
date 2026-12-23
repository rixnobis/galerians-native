#include "ported.h"
#include "registry.h"

// 8019060c  void mindStreams()
//
// What all streams need in every frame. mindSound (8018f514h) for what plays, askPlace (8018fe08h) for where it is, and then, unless one of the functions for streams is at work, the word at 801acb4ch, mindStream (8019014ch) for each of the list in the word at 801acbach, by forEach (80190d50h), with 0 as the argument, and the halfword at 801acb38h becomes 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool always>
void mindAll() {
    call(0x8018f514);
    call(0x8018fe08);
    if (read<u32>(0x801acb4c) && !always) return;
    call(0x80190d50, read<u32>(0x801acbac), 0x8019014cu, 0);
    write<u16>(0x801acb38, 0);
}

void mindStreams() { mindAll<false>(); }

// Also when one is at work.
void mindStreamsBroken() { mindAll<true>(); }

}  // namespace

PORT(0x8019060c, mindStreams, mindStreamsBroken)
