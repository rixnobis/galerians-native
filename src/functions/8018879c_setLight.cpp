#include "ported.h"
#include "registry.h"

// 8018879c  void setLight(s32 light, s32 x, s32 y, s32 z, s32 red, s32 green, s32 blue)
//
// Sets one of three lights. The way to it, minus x, y and z, is made as long as 4096 by the library's VectorNormalS (8017794ch) and is a row of the matrix whose address is in the word at 801eb55ch, 6 bytes for each light. 16 times the colour goes to its three halfwords at 801e2560h, 6 bytes for each as well.
// Then switchLight (80188860h) gets the light and whether it is on, the word for it at 801acaach, so that nothing changes there and the new colour is used.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 times>
void set(s32 light, s32 x, s32 y, s32 z, s32 red, s32 green, s32 blue) {
    const Stack stack(16);
    const Ptr<s32> way{stack.address()};
    way[0] = -x;
    way[1] = -y;
    way[2] = -z;
    call(0x8017794c, way, read<u32>(0x801eb55c) + light * 6);
    const Ptr<u16> colour{0x801e2560 + light * 6};
    colour[0] = red * times;
    colour[1] = green * times;
    colour[2] = blue * times;
    call(0x80188860, light, read<s32>(0x801acaac + light * 4));
}

void setLight(s32 light, s32 x, s32 y, s32 z, s32 red, s32 green, s32 blue) { set<16>(light, x, y, z, red, green, blue); }
void setLightBroken(s32 light, s32 x, s32 y, s32 z, s32 red, s32 green, s32 blue) { set<15>(light, x, y, z, red, green, blue); }

}  // namespace

PORT(0x8018879c, setLight, setLightBroken)
