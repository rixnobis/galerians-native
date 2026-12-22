#include "ported.h"
#include "registry.h"

// 80128ea4  int wantsAction12(const Scene* scene)
//
// Returns 1 when the player presses the button of action 12 (see isPressed, 80165cech) at a moment when the game takes it, and 0 otherwise. The buttons
// are the halfword at 801ac8dch, the ones newly pressed by the look of it. All of these have to hold:
//   the first actor, the player's at 801c1778h, is of kind 0 and in state 0, halfwords at +4 and +185ch
//   its halfwords at +176eh and +1770h are zero, the first being where a hit is noted, and bit 14 of its flags is clear
//   bit 1 of the word at +3ch of the scene is clear, and so is bit 4 of the word at 801e2288h
//   the halfword at 80191340h is zero
//   inputMode (8011ce38h) returns 245 or more
// Action 12 is start or select in most configurations, so this is what opens a menu.
//
// Side effects: none.

using namespace game;

// Everything but the kind of the player, which the function for action 13 doesn't ask about.
bool game::acceptsButton(Ptr<Scene> scene, u32 action) {
    const Actor player = *c_actors;
    if (player.state() || player.wasHit() || read<u16>(player.base + 0x1770) || (player.flags() & 0x4000)) return false;
    if (((*scene).requests() & 2) || read<u16>(0x80191340) || (read<u32>(0x801e2288) & 0x10)) return false;
    return inputMode() >= 245 && isPressed(action, read<u16>(0x801ac8dc));
}

namespace {

s32 wantsAction12(Ptr<Scene> scene) { return (*c_actors).kind() == 0 && acceptsButton(scene, 12); }

// Takes it whoever the player is.
s32 wantsAction12Broken(Ptr<Scene> scene) { return acceptsButton(scene, 12); }

}  // namespace

PORT(0x80128ea4, wantsAction12, wantsAction12Broken)
