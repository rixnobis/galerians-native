#include "ported.h"
#include "registry.h"

// 80188860  void switchLight(s32 light, s32 on)
//
// Switches one of the three lights on or off, but only while the halfword at 801acaa8h is 1. The second argument is kept in the word for the light at 801acaach. The colours of the lights are in the matrix whose address is in the word at 801eb554h, a column for each, red, green and blue from the top. With 0 its column becomes 0. Otherwise it gets the three halfwords of the light at 801e2560h, 6 bytes for each.
// Then setLightColours (8018bfb8h) loads the matrix into the GTE.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 numbers>
void turn(s32 light, s32 on) {
    if (read<s16>(0x801acaa8) != 1) return;
    write<s32>(0x801acaac + light * 4, on);
    const u32 matrix = read<u32>(0x801eb554);
    for (u32 i = 0; i < numbers; i++) write<u16>(matrix + light * 2 + i * 6, on ? read<u16>(0x801e2560 + light * 6 + i * 2) : 0);
    call(0x8018bfb8, read<u32>(0x801eb554));
}

void switchLight(s32 light, s32 on) { turn<3>(light, on); }

// Leaves blue as it was.
void switchLightBroken(s32 light, s32 on) { turn<2>(light, on); }

}  // namespace

PORT(0x80188860, switchLight, switchLightBroken)
