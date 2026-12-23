#include "drive.h"
#include "registry.h"

// 8018f5c8  void beginPause()
//
// The word at 801acb68h becomes 1, commands are under way, and sendPause (8018f738h) follows.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 how>
void begin() {
    drive::setBusy();
    call(how);
}

void beginPause() { begin<0x8018f738>(); }

// Only asks.
void beginPauseBroken() { begin<0x8018f814>(); }

}  // namespace

PORT(0x8018f5c8, beginPause, beginPauseBroken)
