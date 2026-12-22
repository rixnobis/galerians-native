#include "ported.h"
#include "registry.h"

// 8012708c  void timeOf(u32 frames, u16 out[3])
//
// Turns a number of frames, 30 to the second, into seconds, minutes and hours, a halfword each. Hours stop at 99.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 most>
void split(u32 frames, Ptr<u16> out) {
    const u32 seconds = frames / 30, minutes = seconds / 60, hours = minutes / 60;
    out[0] = seconds % 60;
    out[1] = minutes % 60;
    out[2] = hours < most ? hours : most;
}

void timeOf(u32 frames, Ptr<u16> out) { split<99>(frames, out); }

// Lets the hours go one further.
void timeOfBroken(u32 frames, Ptr<u16> out) { split<100>(frames, out); }

}  // namespace

PORT(0x8012708c, timeOf, timeOfBroken)
