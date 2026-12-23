#include "ported.h"
#include "registry.h"

// 80185c0c  void setUpPads()
//
// The 36 bytes at 801e2290h and the 36 behind them, for what the two pads send, become 0. setRepeating (80185c98h) gets 8, 1 and f9ffh for each: all buttons but two repeat, after 8 frames and then every second one. 801866fch gets the two addresses, and 80182790h begins to ask the pads.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u16 repeating>
void setUp() {
    for (u32 i = 0; i < 72; i += 4) write<u32>(0x801e2290 + i, 0);
    for (u32 port = 0; port < 2; port++) call(0x80185c98, port, 8, 1, repeating);
    call(0x801866fc, 0x801e2290u, 0x801e22b4u);
    call(0x80182790);
}

void setUpPads() { setUp<0xf9ff>(); }
void setUpPadsBroken() { setUp<0xffff>(); }

}  // namespace

PORT(0x80185c0c, setUpPads, setUpPadsBroken)
