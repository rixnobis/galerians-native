#include "ported.h"
#include "registry.h"

// 80164a34  s32 whichDisc()
//
// Asks which disc is in the drive. Without asking it is 0 when the word at 80193e08h isn't zero. Otherwise it waits until files can be read (8018f254h, with finishFrame, 80185a7ch, in between), looks for a file, up to 60 times, with CdSearchFile and the name at 8011ae34h, and reads its first sector: CdControl(2), which is CdlSetloc, CdRead(1) to 801cc2c0h with mode 128, and
// CdReadSync(1) with finishFrame between the times it is asked, from the start again when that says -1.
// The sector starts with a text, and if it isn't the one at 8011ae40h the result is -1. If it is, it is the byte at +12h.
// When the file isn't found the result is -1, too, or what an earlier sector says, by a register that is left from the caller.
//
// Side effects: those, and the library's. The place of the file is on the stack.

using namespace game;

namespace {

template <s32 tries>
s32 ask() {
    constexpr u32 c_sector = 0x801cc2c0;
    if (read<u32>(0x80193e08)) return 0;
    while (!library::filesReady()) library::finishFrame();
    const Stack stack(24);
    s32 left = tries;
    while (left && !call<u32>(0x80174dc0, stack.address(), 0x8011ae34u)) left--;
    if (!left) return -1;
    for (s32 state = -1; state;) {
        if (state == -1) {
            library::cdControl(2, stack.address(), 0);
            call(0x80175e30, 1, c_sector, 128);
        } else {
            library::finishFrame();
        }
        state = call<s32>(0x80175fcc, 1, 0);
    }
    return call<s32>(0x8017d5a0, c_sector, 0x8011ae40u) ? -1 : read<u8>(c_sector + 18);
}

}  // namespace

s32 game::whichDisc() { return ask<60>(); }

namespace {

// Doesn't look for it.
s32 whichDiscBroken() { return ask<0>(); }

}  // namespace

PORT(0x80164a34, whichDisc, whichDiscBroken)
