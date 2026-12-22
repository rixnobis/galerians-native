#include "ported.h"
#include "registry.h"

// 8014949c  s32 setHint(u16 value, u16 other)
//
// Writes two halfwords of the scene, at +664h and +666h, unless bit 23 of the player's flags is set. What they are for isn't known; raiseGauge (80149360h) reads the one behind them. Returns 0 either way.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 bit>
s32 set(u32 value, u32 other) {
    if (c_actors[0].flags() & bit) return 0;
    write<u16>(c_scene.address() + 0x666, other);
    write<u16>(c_scene.address() + 0x664, value);
    return 0;
}

}  // namespace

s32 game::setHint(u32 value, u32 other) { return set<0x800000>(value, other); }

namespace {

// Never stops.
s32 setHintBroken(u32 value, u32 other) { return set<0>(value, other); }

}  // namespace

PORT(0x8014949c, setHint, setHintBroken)
