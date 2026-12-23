#include "ported.h"
#include "registry.h"

// 801871e4  u32 isUsable(u32 what)
//
// 0 when the halfword at +230 of something isn't 0 and the byte at +70 is 255, and otherwise 1. Nothing calls it, and I don't know what it is about.
//
// Side effects: none.

using namespace game;

namespace {

template <u8 none>
u32 usable(u32 what) { return !(read<u16>(what + 230) && read<u8>(what + 70) == none); }

u32 isUsable(u32 what) { return usable<255>(what); }
u32 isUsableBroken(u32 what) { return usable<254>(what); }

}  // namespace

PORT(0x801871e4, isUsable, isUsableBroken)
