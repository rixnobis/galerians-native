#include "ported.h"
#include "registry.h"

// 80165944  void stopRumble()
//
// Hands a level of 0 to both functions sendLevels (80165860h) uses, for each of the two pads, and then turns the pads off for that one: zeroes the bytes at 801ccb38h and 801ccb39h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 pads>
void stop() {
    for (s32 pad = 0; pad < pads; pad++) call(0x80186428, pad, 0);
    for (s32 pad = 0; pad < pads; pad++) call(0x80186448, pad, 0);
    write<u8>(0x801ccb38, 0);
    write<u8>(0x801ccb39, 0);
}

void stopRumble() { stop<2>(); }

// Only the first pad.
void stopRumbleBroken() { stop<1>(); }

}  // namespace

PORT(0x80165944, stopRumble, stopRumbleBroken)
