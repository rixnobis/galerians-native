#include "ported.h"
#include "registry.h"

// 8018f4cc  u32 isAtWork()
//
// Whether something happens with the sound from the disc: 1 when there is a request in the word at 801eb6d8h, or the word at 801acb68h isn't 0, or the state in the one at 801eb6c8h is 2, playing. Otherwise 0.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 playing>
u32 atWork() { return read<u32>(0x801eb6d8) || read<u32>(0x801acb68) || read<u32>(0x801eb6c8) == playing; }

u32 isAtWork() { return atWork<2>(); }
u32 isAtWorkBroken() { return atWork<1>(); }

}  // namespace

PORT(0x8018f4cc, isAtWork, isAtWorkBroken)
