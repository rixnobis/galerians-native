#include "mesh.h"
#include "registry.h"

// 8018bfe8  void setLightFromAll(s32 red, s32 green, s32 blue)
//
// Sets the colour of the light that is everywhere in the GTE, control registers 13 to 15, by 16 times the three numbers.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <s32 times>
void set(s32 red, s32 green, s32 blue) {
    gte::setControl(13, red * times);
    gte::setControl(14, green * times);
    gte::setControl(15, blue * times);
}

void setLightFromAll(s32 red, s32 green, s32 blue) { set<16>(red, green, blue); }
void setLightFromAllBroken(s32 red, s32 green, s32 blue) { set<8>(red, green, blue); }

}  // namespace

PORT(0x8018bfe8, setLightFromAll, setLightFromAllBroken)
