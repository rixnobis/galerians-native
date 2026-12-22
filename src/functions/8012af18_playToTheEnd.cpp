#include "ported.h"
#include "registry.h"

// 8012af18  void playToTheEnd(u32 number)
//
// Has a piece of sound played from the disc, startStream (8016560ch) with 0 as its first argument, which that one doesn't use, and waits, a frame at a time, until isBusy (801654a8h) says 0, by its low half. After that 60 frames more go by.
//
// Side effects: those of startStream, and the other tasks go on meanwhile. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 more>
void playAndWait(u32 number) {
    startStream(0, number);
    while (s16(isBusy())) library::nextFrame();
    for (s32 i = 0; i < more; i++) library::nextFrame();
}

void playToTheEnd(u32 number) { playAndWait<60>(number); }

// Goes on a frame earlier.
void playToTheEndBroken(u32 number) { playAndWait<59>(number); }

}  // namespace

PORT(0x8012af18, playToTheEnd, playToTheEndBroken)
