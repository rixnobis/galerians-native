#include "ported.h"
#include "registry.h"

// 801858c0  u32 getMemory(u32 size)
//
// The same as allocate (801855b4h), which it calls.
//
// Side effects: those of that.

using namespace game;

namespace {

template <u32 more>
u32 get(u32 size) { return library::allocate(size + more); }

u32 getMemory(u32 size) { return get<0>(size); }
u32 getMemoryBroken(u32 size) { return get<4>(size); }

}  // namespace

PORT(0x801858c0, getMemory, getMemoryBroken)
