#include "drive.h"
#include "registry.h"

// 8018f860  void playWasSent(s32 how)
//
// What is called when the commands of sendPlay (8018f690h) are through (see drive.h). If the word at 801acb7ch isn't 0 it is to stop: that becomes 0, CdReadyCallback(0) (801731d8h), the state at 801eb6c8h 3, and the words at 801acb68h and 801acb80h 1 and 5.
// Otherwise, with 0, all went well, the word at 801acb80h becomes 3, and the drive is asked how it is: any mode, -1, command 15, and runCommands (8018fc88h) with lookIfPlaying (8018f0f8h) and 8. The word at 801acb70h, how loud, becomes the one at 801acb6ch, for sendVolume (8018f534h).
// With 1, it failed too often, the word at 801acb68h becomes 0, the four words of what is being done are asked for again, the state becomes 1, and the word at 801acb20h counts that. With 2 it is to stop as well, and the word at 801acb7ch becomes 0. With anything else nothing.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 one>
void go(s32 how) {
    Ref<u32> stops(0x801acb7c);
    if (stops || how == 2) {
        stops = 0;
        drive::beginStopping();
    } else if (how == 1) {
        write<u32>(0x801acb68, 0);
        drive::copyFour(drive::c_done, drive::c_asked);
        write<u32>(drive::c_done, 1);
        Ref<u32>(0x801acb20) += one;
    } else if (how == 0) {
        write<u32>(0x801acb80, 2 + one);
        drive::setMode(-1);
        drive::add(15);
        drive::run(0x8018f0f8, 8);
        write<u32>(0x801acb70, read<u32>(0x801acb6c));
        call(0x8018f534);
    }
}

void playWasSent(s32 how) { go<1>(how); }
void playWasSentBroken(s32 how) { go<2>(how); }

}  // namespace

PORT(0x8018f860, playWasSent, playWasSentBroken)
