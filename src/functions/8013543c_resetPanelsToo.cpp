#include "ported.h"
#include "registry.h"

// 8013543c  void resetPanelsToo()
//
// Does the same as resetPanels (80134cc4h), in a loop: the halfword at +2 of three records of 8 bytes at 801c00f0h and the one at 801c0108h become 0, and the three records of 16 bytes at 801c1468h start anew.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

}  // namespace

void game::resetPanelsToo() { resetPanels(); }

namespace {

// Leaves the row as it is.
void resetPanelsTooBroken() {
    const u16 row = read<u16>(0x801c0108);
    resetPanels();
    write<u16>(0x801c0108, row);
}

}  // namespace

PORT(0x8013543c, resetPanelsToo, resetPanelsTooBroken)
