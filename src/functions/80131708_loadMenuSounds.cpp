#include "ported.h"
#include "registry.h"
#include "saving.h"

// 80131708  s32 loadMenuSounds()
//
// Loads the sounds of the menu, which dropMenuSounds (80131754h) drops again: addBanks (8012f3bch) with file 158 and the notes at 80191f70h, and what that returns goes to the word at 801bfbe0h. Returns 0 then. While a file is being read, by sceneState (8011c38ch), it does nothing and returns 1, so that it is to be called again.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 file>
s32 load() {
    if (sceneState()) return 1;
    write<u32>(0x801bfbe0, addBanks(c_scene.address(), file, 0x80191f70));
    return 0;
}

}  // namespace

s32 game::loadMenuSounds() { return load<158>(); }

namespace {

// Takes the ones before.
s32 loadMenuSoundsBroken() { return load<157>(); }

}  // namespace

PORT(0x80131708, loadMenuSounds, loadMenuSoundsBroken)
