#include "drive.h"
#include "registry.h"

// 8018f738  void sendPause()
//
// Has the drive pause (see drive.h). The word at 801acb80h becomes 6, any mode will do, -1, and the only command is 9, CdlPause. runCommands (8018fc88h) gets endedPlaying (8018f780h) and 8.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 command>
void pause() {
    write<u32>(0x801acb80, 6);
    drive::setMode(-1);
    drive::add(command);
    drive::run(0x8018f780, 8);
}

void sendPause() { pause<9>(); }

// Stops the motor, too.
void sendPauseBroken() { pause<8>(); }

}  // namespace

PORT(0x8018f738, sendPause, sendPauseBroken)
