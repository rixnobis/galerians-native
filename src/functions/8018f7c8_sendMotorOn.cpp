#include "drive.h"
#include "registry.h"

// 8018f7c8  void sendMotorOn()
//
// Has the drive start its motor (see drive.h): any mode, -1, and command 7. runCommands (8018fc88h) gets 8018f808h and 4.
//
// 8018f808  void motorIsOn()
//
// What is called then: the word at 801acb68h becomes 0, no command is under way any more.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void motorIsOn() { write<u32>(0x801acb68, 0); }
void motorIsOnBroken() { write<u32>(0x801acb68, 2); }

template <s32 tries>
void send() {
    drive::setMode(-1);
    drive::add(7);
    drive::run(0x8018f808, tries);
}

void sendMotorOn() { send<4>(); }
void sendMotorOnBroken() { send<8>(); }

}  // namespace

PORT(0x8018f808, motorIsOn, motorIsOnBroken)
PORT(0x8018f7c8, sendMotorOn, sendMotorOnBroken)
