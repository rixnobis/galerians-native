#include "drive.h"
#include "registry.h"

// 8018f618  void beginMotorOn()
//
// The word at 801acb68h becomes 1, commands are under way, and sendMotorOn (8018f7c8h) follows.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 how>
void begin() {
    drive::setBusy();
    call(how);
}

void beginMotorOn() { begin<0x8018f7c8>(); }

// Pauses.
void beginMotorOnBroken() { begin<0x8018f738>(); }

}  // namespace

PORT(0x8018f618, beginMotorOn, beginMotorOnBroken)
