#include "ported.h"
#include "registry.h"

// 80185a18  void resetFrames()
//
// What finishFrame (80185a7ch) begins with: the word at 801e2278h, for VSync, becomes 2, the one at 801e227ch, for DrawSync, 0, the halfwords at 801e2282h and 801e2284h, the frames and the lines, 0, and the word at 801e2288h, in which bit 4 says that a file is being read, 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 frames>
void reset() {
    write<u32>(0x801e2278, frames);
    write<u32>(0x801e227c, 0);
    write<u16>(0x801e2282, 0);
    write<u16>(0x801e2284, 0);
    write<u32>(0x801e2288, 0);
}

void resetFrames() { reset<2>(); }
void resetFramesBroken() { reset<1>(); }

}  // namespace

PORT(0x80185a18, resetFrames, resetFramesBroken)
