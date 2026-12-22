#include "ported.h"
#include "registry.h"

// 80164a0c  s32 stopDisc()
//
// Has the drive stop the disc, CdControl with 8, which is CdlStop, and no parameter. The answer goes to its own stack. Returns what CdControl does.
//
// Side effects: the library's.

using namespace game;

namespace {

template <u32 command>
s32 stop() {
    const Stack stack(16);
    return library::cdControl(command, 0, stack.address());
}

}  // namespace

s32 game::stopDisc() { return stop<8>(); }

namespace {

// Pauses it.
s32 stopDiscBroken() { return stop<9>(); }

}  // namespace

PORT(0x80164a0c, stopDisc, stopDiscBroken)
