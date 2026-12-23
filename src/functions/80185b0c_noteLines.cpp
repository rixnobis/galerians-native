#include "ported.h"
#include "registry.h"

// 80185b0c  void noteLines()
//
// Keeps what root counter 1, the one for horizontal blanks, says, by the library's GetRCnt (8017e0fch), in the halfword at 801e2280h. The library calls this when the GPU has drawn everything.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

void noteLines() { write<u16>(0x801e2280, call<u32>(0x8017e0fc, 0xf2000001u)); }

// Another counter.
void noteLinesBroken() { write<u16>(0x801e2280, call<u32>(0x8017e0fc, 0xf2000000u) + 1); }

}  // namespace

PORT(0x80185b0c, noteLines, noteLinesBroken)
