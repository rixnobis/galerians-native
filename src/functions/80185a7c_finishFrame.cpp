#include "ported.h"
#include "registry.h"

// 80185a7c  void finishFrame()
//
// Everything between two frames. DrawSync (80178d1ch) with the word at 801e227ch, mixNumbers (80185b38h) for new random numbers, and how many lines have gone by, root counter 1, by GetRCnt (8017e0fch), goes to the halfword at 801e2284h. Then VSync (80172350h) with the word at 801e2278h waits for the next frame, ResetRCnt (8017e198h) sets that counter to 0,
// ResetGraph(1) (801789a0h) drops what the GPU hasn't done, readPads (80185a3ch) and mindStreams (8019060ch) follow, and the halfword at 801e2282h counts the frames.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 one>
void finish() {
    library::drawSync(read<u32>(0x801e227c));
    call(0x80185b38);
    write<u16>(0x801e2284, call<u32>(0x8017e0fc, 0xf2000001u));
    library::vSync(read<u32>(0x801e2278));
    call(0x8017e198, 0xf2000001u);
    call(0x801789a0, 1);
    call(0x80185a3c);
    call(0x8019060c);
    Ref<u16>(0x801e2282) += one;
}

void finishFrame() { finish<1>(); }
void finishFrameBroken() { finish<2>(); }

}  // namespace

PORT(0x80185a7c, finishFrame, finishFrameBroken)
