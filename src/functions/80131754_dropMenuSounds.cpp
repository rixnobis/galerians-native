#include "ported.h"
#include "registry.h"
#include "saving.h"

// 80131754  s16 dropMenuSounds()
//
// dropFirstKind (8012f70ch) for the banks at the address in the word at 801bfbe0h, the ones playMenuSound2 (8013177ch) and its like play from. Returns how many that were.
//
// Side effects: those.

using namespace game;

namespace {

}  // namespace

s16 game::dropMenuSounds() { return dropFirstKind(read<u32>(0x801bfbe0)); }

namespace {

// Starts with the bank behind.
s16 dropMenuSoundsBroken() { return dropFirstKind(read<u32>(0x801bfbe0) + 28); }

}  // namespace

PORT(0x80131754, dropMenuSounds, dropMenuSoundsBroken)
