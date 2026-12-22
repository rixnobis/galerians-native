#include "ported.h"
#include "registry.h"

// 80165910  void startRumble(u8 first, u8 second)
//
// Sets which pads sendLevels (80165860h) hands levels over for, the two bytes at 801ccb38h and 801ccb39h, and zeroes the levels, the four before them.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 count>
void start(u32 first, u32 second) {
    for (u32 i = 0; i < count; i++) write<u8>(0x801ccb34 + i, 0);
    write<u8>(0x801ccb38, first);
    write<u8>(0x801ccb39, second);
}

}  // namespace

void game::startRumble(u32 first, u32 second) { start<4>(first, second); }

namespace {

void startRumbleBroken(u32 first, u32 second) { start<3>(first, second); }

}  // namespace

PORT(0x80165910, startRumble, startRumbleBroken)
