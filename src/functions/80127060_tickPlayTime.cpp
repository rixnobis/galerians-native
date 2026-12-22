#include "ported.h"
#include "registry.h"

// 80127060  void tickPlayTime()
//
// Adds one to the unsigned word at 801afdech, up to 10800000 and no further. A larger value is left alone. At sixty
// a second that is fifty hours, which is why it is called play time here; nothing in the function says so.
//
// Side effects: that word, written only when it changes. Returns nothing.

using namespace game;

namespace {

const Ptr<u32> c_time{0x801afdec};
constexpr u32 c_limit = 10800000;

}  // namespace

void game::tickPlayTime() {
    if (*c_time < c_limit) *c_time += 1;
}

namespace {

// Stops one early.
void tickPlayTimeBroken() {
    if (*c_time < c_limit - 1) *c_time += 1;
}

}  // namespace

PORT(0x80127060, tickPlayTime, tickPlayTimeBroken)
