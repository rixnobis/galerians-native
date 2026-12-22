#include "ported.h"
#include "registry.h"

// 8012386c  void setShade(u8 shade)
//
// Writes shade to the three colour bytes, +4 +5 +6, of all 36 primitives of 20 bytes at 801adc98h: the 18 linkMaskedPrimitives (80124c18h)
// hangs on the ordering table, in both frame buffers' copies.
//
// Side effects: those 108 bytes. Returns nothing.

using namespace game;

namespace {

constexpr u32 c_primitives = 0x801adc98;

template <u32 copies>
void shadeAll(u8 shade) {
    for (u32 i = 0; i < 18 * copies; i++) {
        for (u32 channel = 4; channel < 7; channel++) write<u8>(c_primitives + i * 20 + channel, shade);
    }
}

}  // namespace

void game::setShade(u8 shade) { shadeAll<2>(shade); }

namespace {

// Only does the first copy.
void setShadeBroken(u8 shade) { shadeAll<1>(shade); }

}  // namespace

PORT(0x8012386c, setShade, setShadeBroken)
