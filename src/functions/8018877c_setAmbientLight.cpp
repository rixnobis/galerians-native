#include "ported.h"
#include "registry.h"

// 8018877c  void setAmbientLight(s32 red, s32 green, s32 blue)
//
// Hands its arguments to setLightFromAll (8018bfe8h): the colour of the light that is everywhere.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

void setAmbientLight(s32 red, s32 green, s32 blue) { call(0x8018bfe8, red, green, blue); }

// Red for blue.
void setAmbientLightBroken(s32 red, s32 green, s32 blue) { call(0x8018bfe8, blue, green, red); }

}  // namespace

PORT(0x8018877c, setAmbientLight, setAmbientLightBroken)
