#include "drive.h"
#include "registry.h"

// 8018f0f8  void lookIfPlaying(s32 how)
//
// What is called when the commands are through that ask the drive how it is, after it was told to play (see drive.h). If the word at 801acb7ch isn't 0 it is to stop: that becomes 0, CdReadyCallback(0) (801731d8h), the state at 801eb6c8h 3, and the words at 801acb68h and 801acb80h 1 and 5.
// Otherwise, with 0, all went well, by its status in the word at 801acb98h: bit 5, it reads, or bit 7, it plays, when the word at 801eb6d4h, which sound, is 255. If the bit is set the word at 801acb80h becomes 4 and the one at 801acb68h 0. If not it is asked again: any mode, -1 in the word at 801acba8h, command 15, CdlGetparam, without a parameter, and runCommands (8018fc88h) with this function and 8. In both cases the word at 801acb2ch is 1 from now on, so that askPlace (8018fe08h) works.
// With 2 it is to stop as well, and the word at 801acb7ch becomes 0. With anything else nothing.
//
// 8018fdf0  u32 lastStatus()
//
// Returns the word at 801acb98h, what the drive said last about itself.
//
// 8018fe78  void keepAsking()
//
// Sets the word at 801acb2ch to 1.
//
// 8018fde4  void wantMode(s32 mode)
//
// Sets the word at 801acba8h, the mode the drive should have.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

u32 lastStatus() { return read<u32>(0x801acb98); }
u32 lastStatusBroken() { return read<u32>(0x801acb98) ^ 0xa0; }

void keepAsking() { write<u32>(0x801acb2c, 1); }
void keepAskingBroken() { write<u32>(0x801acb2c, 2); }

void wantMode(s32 mode) { write<s32>(0x801acba8, mode); }
void wantModeBroken(s32 mode) { write<s32>(0x801acba8, mode ^ 1); }

template <u32 reads>
void look(s32 how) {
    Ref<u32> stops(0x801acb7c);
    if (stops || how == 2) {
        stops = 0;
        drive::beginStopping();
        return;
    }
    if (how) return;
    const u32 status = call<u32>(0x8018fdf0);
    call(0x8018fe78);
    if (status & (read<u32>(0x801eb6d4) == 255 ? 0x80 : reads)) {
        write<u32>(0x801acb80, 4);
        write<u32>(0x801acb68, 0);
        return;
    }
    drive::setMode(-1);
    drive::add(15);
    drive::run(0x8018f0f8, 8);
}

void lookIfPlaying(s32 how) { look<0x20>(how); }

// By whether it seeks.
void lookIfPlayingBroken(s32 how) { look<0x40>(how); }

}  // namespace

PORT(0x8018fdf0, lastStatus, lastStatusBroken)
PORT(0x8018fe78, keepAsking, keepAskingBroken)
PORT(0x8018fde4, wantMode, wantModeBroken)
PORT(0x8018f0f8, lookIfPlaying, lookIfPlayingBroken)
