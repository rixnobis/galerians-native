#include "ported.h"
#include "registry.h"

// 8018f514  void mindSound()
//
// Calls runSound (8018eed4h).
//
// Side effects: those of that. Returns nothing.

using namespace game;

namespace {

void mindSound() { call(0x8018eed4); }

// Only takes the answer.
void mindSoundBroken() { call(0x8018fb78); }

}  // namespace

PORT(0x8018f514, mindSound, mindSoundBroken)
