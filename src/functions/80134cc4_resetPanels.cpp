#include "ported.h"
#include "registry.h"

// 80134cc4  void resetPanels()
//
// Clears the halfwords at 801c00f2h, 801c00fah, 801c0102h and 801c0108h, and sets three records of 16 bytes from 801c1468h on: 4 at +2, 32 times the record's number at +0ah and +0ch, and 0 at +0, +4 and +6. The halfwords at +8 and +0eh are left alone. What they are isn't known from here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 apart>
void reset() {
    for (u32 at : {0x801c00f2, 0x801c00fa, 0x801c0102, 0x801c0108}) write<u16>(at, 0);
    for (s32 i = 0; i < 3; i++) {
        const Ptr<u16> record{0x801c1468 + i * 16};
        record[0] = 0;
        record[1] = 4;
        record[2] = 0;
        record[3] = 0;
        record[5] = i * apart;
        record[6] = i * apart;
    }
}

}  // namespace

void game::resetPanels() { reset<32>(); }

namespace {

void resetPanelsBroken() { reset<31>(); }

}  // namespace

PORT(0x80134cc4, resetPanels, resetPanelsBroken)
