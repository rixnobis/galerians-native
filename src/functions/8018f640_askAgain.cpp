#include "drive.h"
#include "registry.h"

// 8018f640  void askAgain()
//
// What playWasSent (8018f860h) does when playing failed, by itself (see drive.h): the four words of what is being done are asked for again, the state becomes 1 and the word at 801acb68h 0, and the one at 801acb20h counts it.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 one>
void ask() {
    drive::copyFour(drive::c_done, drive::c_asked);
    write<u32>(0x801acb68, 0);
    write<u32>(drive::c_done, 1);
    Ref<u32>(0x801acb20) += one;
}

void askAgain() { ask<1>(); }
void askAgainBroken() { ask<2>(); }

}  // namespace

PORT(0x8018f640, askAgain, askAgainBroken)
