#include "ported.h"
#include "registry.h"

// 80128f90  int wantsAction13(const Scene* scene)
//
// The same as wantsAction12 (80128ea4h) for the button of action 13, except that it doesn't ask what kind the player is.
//
// Side effects: none.

using namespace game;

namespace {

s32 wantsAction13(Ptr<Scene> scene) { return acceptsButton(scene, 13); }

// Asks about the kind too.
s32 wantsAction13Broken(Ptr<Scene> scene) { return (*c_actors).kind() == 0 && acceptsButton(scene, 13); }

}  // namespace

PORT(0x80128f90, wantsAction13, wantsAction13Broken)
