#include "ported.h"
#include "registry.h"

// 80188754  void setColour(u8 red, u8 green, u8 blue)
//
// Sets the first three bytes at the address in the word at 801e2590h, the colour shapes are drawn with.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 last>
void setBytes(u8 red, u8 green, u8 blue) {
    const Ptr<u8> colour{read<u32>(0x801e2590)};
    colour[0] = red;
    colour[1] = green;
    colour[last] = blue;
}

void setColour(u8 red, u8 green, u8 blue) { setBytes<2>(red, green, blue); }
void setColourBroken(u8 red, u8 green, u8 blue) { setBytes<3>(red, green, blue); }

}  // namespace

PORT(0x80188754, setColour, setColourBroken)
