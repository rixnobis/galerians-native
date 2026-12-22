#include "ported.h"
#include "registry.h"

// 80125674  void startPanBack(Pan* pan)
//
// Has panBack (801256a8h) run next to a task, with the scene and the structure: callInTask, in the slot 0.
//
// Side effects: those of callInTask. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 slot>
void start(u32 how) { library::callInTask(0x801256a8, slot, 0x801af308, how); }

void startPanBack(u32 how) { start<0>(how); }

// In any slot.
void startPanBackBroken(u32 how) { start<-1>(how); }

}  // namespace

PORT(0x80125674, startPanBack, startPanBackBroken)
