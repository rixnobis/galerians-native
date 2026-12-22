#include "ported.h"
#include "registry.h"

// 801353ec  void resetEntry(u32, s16 which)
//
// Sets an entry of a menu to where it starts, in two arrays: the halfword at +2 of the record of 8 bytes at 801c00f0h becomes 0, and of the one of 16 bytes at 801c1468h those at +0, +4 and +6 become 0, the one at +2 becomes 4, and the ones at +10 and +12 32 times
// the number of the entry. In the function that calls this, those at +4 and +6 are compared with each other, and so are those at +10 and +12: something has arrived when they are the same.
// The first argument, which the caller does give, isn't used.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 height>
void reset(s16 which) {
    write<u16>(0x801c00f0 + which * 8 + 2, 0);
    const Ptr<u16> entry{0x801c1468 + which * 16};
    entry[0] = 0;
    entry[1] = 4;
    entry[2] = 0;
    entry[3] = 0;
    entry[5] = which * height;
    entry[6] = which * height;
}

}  // namespace

void game::resetEntry(u32, s16 which) { reset<32>(which); }

namespace {

// Has them half as far apart.
void resetEntryBroken(u32, s16 which) { reset<16>(which); }

}  // namespace

PORT(0x801353ec, resetEntry, resetEntryBroken)
