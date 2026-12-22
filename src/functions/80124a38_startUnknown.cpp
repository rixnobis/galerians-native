#include "ported.h"
#include "registry.h"

// 80124a38  void startUnknown(u32 what, u32, u32, u32 leftover)
//
// Has the function at 80124a64h run next to a task, with the argument, with callInTask in the slot 0. That function isn't ported: its jump table isn't where one would look for it. The library gets a second argument for it, too, which is whatever is in $a3.
//
// Side effects: those of callInTask. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 more>
void start(u32 what, u32 leftover) { library::callInTask(0x80124a64, 0, what + more, leftover); }

void startUnknown(u32 what, u32, u32, u32 leftover) { start<0>(what, leftover); }

// Another argument.
void startUnknownBroken(u32 what, u32, u32, u32 leftover) { start<1>(what, leftover); }

}  // namespace

PORT(0x80124a38, startUnknown, startUnknownBroken)
