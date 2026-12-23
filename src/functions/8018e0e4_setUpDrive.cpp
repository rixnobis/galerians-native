#include "ported.h"
#include "registry.h"

// 8018e0e4  void setUpDrive()
//
// CdInit (80176100h), until it works, CdSetDebug(0) (80173108h), and CdControl (8017345ch) with CdlSetmode, 14, and the mode 80h, double speed.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 mode>
void setUp() {
    const Stack parameter(8);
    write<u8>(parameter.address(), mode);
    while (!call<s32>(0x80176100)) {
    }
    call(0x80173108, 0);
    library::cdControl(14, parameter.address(), 0);
}

void setUpDrive() { setUp<0x80>(); }

// At single speed.
void setUpDriveBroken() { setUp<0>(); }

}  // namespace

PORT(0x8018e0e4, setUpDrive, setUpDriveBroken)
