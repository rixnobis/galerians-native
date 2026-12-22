#include "ported.h"
#include "registry.h"

// 80134d30  void resetItemMenu()
//
// Puts a group of variables back to their starting values.
//   801c1468h  three records of 16 bytes: the halfwords at +10 and +12 become 32 times the record's number, the one at +14 zero
//   801c1498h  the record after them: the halfword at +0 becomes -1 and the one at +2 zero
//   801c00b0h  three pairs of halfwords, copied from 801929f8h
//   801c0108h  halfword, zero
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 spacing>
void reset() {
    for (s32 i = 0; i < 3; i++) {
        const u32 record = 0x801c1468 + i * 16;
        write<s16>(record + 10, i * spacing);
        write<s16>(record + 12, i * spacing);
        write<s16>(record + 14, 0);
    }
    write<s16>(0x801c0108, 0);
    write<s16>(0x801c1498, -1);
    write<s16>(0x801c149a, 0);
    for (u32 i = 0; i < 12; i += 2) write<u16>(0x801c00b0 + i, read<u16>(0x801929f8 + i));
}

}  // namespace

void game::resetItemMenu() { reset<32>(); }

namespace {

// Spaces the records by 16.
void resetItemMenuBroken() { reset<16>(); }

}  // namespace

PORT(0x80134d30, resetItemMenu, resetItemMenuBroken)
