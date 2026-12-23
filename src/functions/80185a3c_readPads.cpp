#include "ported.h"
#include "registry.h"

// 80185a3c  void readPads()
//
// Takes in what both pads have sent, by takePad (80185cc8h): the 36 bytes at 801e2290h for the first, and the ones behind them for the second, both with 0 as the third argument.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 size>
void readBoth() {
    for (u32 port = 0; port < 2; port++) call(0x80185cc8, 0x801e2290 + port * size, port, 0);
}

void readPads() { readBoth<36>(); }

// The first one for both.
void readPadsBroken() { readBoth<0>(); }

}  // namespace

PORT(0x80185a3c, readPads, readPadsBroken)
