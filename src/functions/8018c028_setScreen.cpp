#include "ported.h"
#include "registry.h"

// 8018c028  void setScreen(s32 distance)
//
// Sets how far away the screen is, control register 26 of the GTE. This should have come with setLens (8018842ch), which is all that calls it.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

void setScreen(s32 distance) { setGteControl(26, distance); }
void setScreenBroken(s32 distance) { setGteControl(26, distance + 1); }

}  // namespace

PORT(0x8018c028, setScreen, setScreenBroken)
