#include "ported.h"
#include "registry.h"

// 801654a8  int isBusy()
//
// Returns 0 when the word at 801939e8h, an address, is zero, and otherwise whether the library function 80190920h gives anything but zero for it: 1 or 0. That function returns the
// two low bits of a word of what the address points at, so this looks like asking whether something is still going on.
//
// Side effects: none.

using namespace game;

namespace {

}  // namespace

s32 game::isBusy() {
    const u32 what = read<u32>(0x801939e8);
    return what && call<s32>(0x80190920, what);
}

namespace {

// Returns the bits themselves.
s32 isBusyBroken() {
    const u32 what = read<u32>(0x801939e8);
    return what ? call<s32>(0x80190920, what) : 0;
}

}  // namespace

PORT(0x801654a8, isBusy, isBusyBroken)
