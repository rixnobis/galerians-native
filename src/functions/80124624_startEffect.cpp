#include "ported.h"
#include "registry.h"

// 80124624  void startEffect(u32 what)
//
// Like startOnce (801251b4h) for another function of the game, 80124664h: when the halfword at 801adc8ah is zero, hands it to the library's 80184d00h, with 0 for the slot and the scene and the argument
// for what it is called with. The halfword isn't set here, so it has to be the function that does it.
// What the effect is isn't visible from here; the callers are actors doing something.
//
// Side effects: what the library does. Returns nothing.

using namespace game;

namespace {

template <bool always>
void start(u32 what) {
    if (always || !read<u16>(0x801adc8a)) library::callInTask(0x80124664, 0, c_scene.address(), what);
}

}  // namespace

void game::startEffect(u32 what) { start<false>(what); }

namespace {

// Starts it again.
void startEffectBroken(u32 what) { start<true>(what); }

}  // namespace

PORT(0x80124624, startEffect, startEffectBroken)
