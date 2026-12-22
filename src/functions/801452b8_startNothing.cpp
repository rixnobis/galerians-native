#include "ported.h"
#include "registry.h"

// 801452b8  void startNothing(u32 a, s16 b)
//
// Has the library's 80184d00h start the function 801452b0h, slot 0, with the two. That function is a return and nothing else, so this does nothing: left of something that was taken out.
//
// Side effects: what the library does for a task. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 more>
void start(u32 a, s16 b) { library::callInTask(0x801452b0, 0, a, s32(b) + more); }

void startNothing(u32 a, s16 b) { start<0>(a, b); }

// Hands on another number.
void startNothingBroken(u32 a, s16 b) { start<1>(a, b); }

}  // namespace

PORT(0x801452b8, startNothing, startNothingBroken)
