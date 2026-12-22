#include "ported.h"
#include "registry.h"

// 801238b4  void setPiecesColour(u8 red, u8 green, u8 blue)
//
// Writes a colour to all 36 pieces of the room's picture that are drawn over the actors, 20 bytes each from 801adc98h on, at +4: setShade (8012386ch) for three different values.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 pieces>
void set(u8 red, u8 green, u8 blue) {
    for (u32 i = 0; i < pieces; i++) {
        const u32 piece = 0x801adc98 + i * 20;
        write<u8>(piece + 4, red);
        write<u8>(piece + 5, green);
        write<u8>(piece + 6, blue);
    }
}

}  // namespace

void game::setPiecesColour(u8 red, u8 green, u8 blue) { set<36>(red, green, blue); }

namespace {

// Leaves out the last one.
void setPiecesColourBroken(u8 red, u8 green, u8 blue) { set<35>(red, green, blue); }

}  // namespace

PORT(0x801238b4, setPiecesColour, setPiecesColourBroken)
