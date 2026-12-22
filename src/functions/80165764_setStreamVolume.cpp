#include "ported.h"
#include "registry.h"

// 80165764  void setStreamVolume(s32 volume)
//
// Sets how loud the disc is while a stream plays from it: setVolume (8012ec54h) with 127, and setDiscVolume (8016536ch) for both sides with the argument divided by 255, rounded toward zero and cut to a byte. The library calls it.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 divisor>
void set(s32 volume) {
    setVolume(127);
    const u8 side = volume / divisor;
    setDiscVolume(side, side);
}

void setStreamVolume(s32 volume) { set<255>(volume); }

void setStreamVolumeBroken(s32 volume) { set<256>(volume); }

}  // namespace

PORT(0x80165764, setStreamVolume, setStreamVolumeBroken)
