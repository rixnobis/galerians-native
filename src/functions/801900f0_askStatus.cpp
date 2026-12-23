#include "ported.h"
#include "registry.h"

// 801900f0  void askStatus()
//
// Sends command 1, CdlNop, to the drive, to know how it is, with 8019012ch for what is called next. See modeWasSet (8018ffe0h) for how.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

// The next command, and what is called when it is done.
void send(u8 command, u32 parameter, u32 whenDone) {
    write<u32>(0x801acb34, whenDone);
    write<u32>(0x801acb2c, 0);
    write<u32>(0x801acb9c, command);
    call(0x80173328, command, parameter);
}

void askStatus() { send(1, 0, 0x8019012c); }
void askStatusBroken() { send(1, 0, 0x801900f0); }

}  // namespace

PORT(0x801900f0, askStatus, askStatusBroken)
