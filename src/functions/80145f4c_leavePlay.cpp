#include "ported.h"
#include "registry.h"

// 80145f4c  s32 leavePlay(unused, unused, unused, u32 leftover)
//
// Takes the game out of the player's hands and says whether the player's body is ready for it. Sets bit 27 of the scene's word at +0ae8h, calls startOnce (801251b4h), clears bit 17 of the player's flags
// (clearFlag17, 80144128h). When bit 7 of the scene's word is set that is all, and it returns 1.
// Otherwise sets bit 3 of the flags at +1858h of every actor that is there (+4 not -1), and returns 1 when the player's state, the halfword at +185ch, is 0 or 24, unless
// the animation at +72h is one of 71, 72 and 73 and bit 1 of the flags isn't set: those have to end first. Returns 0 for that and for any other state.
// What startOnce passes on in $a3 is what this one was called with.
//
// Side effects: those words, and those of startOnce.

using namespace game;

namespace {

template <s32 last>
s32 leave(u32 leftover) {
    const Scene scene = *c_scene;
    const Actor player = *c_actors;
    scene.flags() |= 0x08000000;
    startOnce(0, 0, 0, leftover);
    clearFlag17(c_actors);
    if (scene.flags() & 0x80) return 1;
    for (s32 i = 0; i < 4; i++) {
        const Actor actor = c_actors[i];
        if (actor.kind() != -1) actor.flags() |= 8;
    }
    const u16 state = player.state();
    if (state != 24 && state != 0) return 0;
    const u16 animation = player.animation();
    if (animation < 71 || animation > last) return 1;
    return player.flags() & 2 ? 1 : 0;
}

}  // namespace

s32 game::leavePlay(u32, u32, u32, u32 leftover) { return leave<73>(leftover); }

namespace {

// Forgets the last of the three animations.
s32 leavePlayBroken(u32, u32, u32, u32 leftover) { return leave<72>(leftover); }

}  // namespace

PORT(0x80145f4c, leavePlay, leavePlayBroken)
