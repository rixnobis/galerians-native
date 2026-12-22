#include "ported.h"
#include "registry.h"

// 80123dec  int sceneStateAgain()
//
// Calls sceneState and returns what it does. There is nothing else in it.
//
// 8011c38c  int sceneState()
//
// Returns the word at 801acbb8h. The callers ask whether it is zero; the name is a guess.
//
// Side effects: none in either.

using namespace game;

s32 game::sceneState() { return read<s32>(0x801acbb8); }

namespace {

// Only the low halfword.
s32 sceneStateBroken() { return read<s16>(0x801acbb8); }

s32 sceneStateAgain() { return sceneState(); }

// Turns it into a yes or no.
s32 sceneStateAgainBroken() { return sceneState() != 0; }

}  // namespace

PORT(0x8011c38c, sceneState, sceneStateBroken)
PORT(0x80123dec, sceneStateAgain, sceneStateAgainBroken)
