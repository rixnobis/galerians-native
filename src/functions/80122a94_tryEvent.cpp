#include "ported.h"
#include "registry.h"

// 80122a94  s32 tryEvent(unused, unused, unused, u32 leftover)
//
// Starts the function 80122ae4h as an event of the scene, freezing the actors, with startEvent (80125fach), and returns 1; or returns 0 when isAllowed (80126200h) says no.
// startEvent's fourth argument is what $a3 had. What that event is I haven't looked at.
//
// Side effects: those of startEvent.

using namespace game;

namespace {

template <s16 freezes>
s32 attempt(u32 leftover) {
    if (!isAllowed(c_scene)) return 0;
    startEvent(c_scene, 0x80122ae4, freezes, leftover);
    return 1;
}

}  // namespace

s32 game::tryEvent(u32, u32, u32, u32 leftover) { return attempt<1>(leftover); }

namespace {

// Lets the actors move on.
s32 tryEventBroken(u32, u32, u32, u32 leftover) { return attempt<0>(leftover); }

}  // namespace

PORT(0x80122a94, tryEvent, tryEventBroken)
