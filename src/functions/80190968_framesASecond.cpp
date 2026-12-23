#include "ported.h"
#include "registry.h"

// 80190968  u32 framesASecond()
//
// 240 when the word at 801acb3ch, what setUpStreams (80190594h) was given, is 1, and otherwise 60.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 fast>
u32 rate() { return read<u32>(0x801acb3c) == 1 ? fast : 60; }

u32 framesASecond() { return rate<240>(); }
u32 framesASecondBroken() { return rate<120>(); }

}  // namespace

PORT(0x80190968, framesASecond, framesASecondBroken)
