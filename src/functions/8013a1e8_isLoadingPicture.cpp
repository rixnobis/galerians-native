#include "ported.h"
#include "registry.h"

// 8013a1e8  s32 isLoadingPicture()
//
// The same as sceneState (8011c38ch), which it calls: the word at 801acbb8h, the one claimLoader (8011c244h) sets to 1. The name is a guess, by there being two of these.
//
// Side effects: none.

using namespace game;

namespace {

s32 isLoadingPicture() { return sceneState(); }

// Says the opposite.
s32 isLoadingPictureBroken() { return !sceneState(); }

}  // namespace

PORT(0x8013a1e8, isLoadingPicture, isLoadingPictureBroken)
