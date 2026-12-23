#include "ported.h"
#include "registry.h"

// 801864b8  void useSticks(u8 port, s32 on)
//
// Whether the left stick of a pad, whose 64 bytes are at 801ac900h by its port, counts as buttons, bit 0 of the byte at +59 (see takeSticks, 80185f68h): set with 1, and cleared with anything else.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 yes>
void use(u8 port, s32 on) {
    Ref<u8> sticks(0x801ac900 + port * 64 + 59);
    sticks = (sticks & 0xfe) | (on == yes);
}

void useSticks(u8 port, s32 on) { use<1>(port, on); }
void useSticksBroken(u8 port, s32 on) { use<0>(port, on); }

}  // namespace

PORT(0x801864b8, useSticks, useSticksBroken)
