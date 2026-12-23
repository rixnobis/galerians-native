#include "ported.h"
#include "registry.h"

// 80185c98  void setRepeating(u8 port, u8 delay, u8 period, u16 buttons)
//
// How the buttons of a pad repeat, see takeButtons (80185e14h): the bytes at +16 and +17 of the pad at 801ac900h, 64 bytes for each port, become the second and third argument, and the halfword at +14 the fourth. Nothing happens for a port above 1.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 ports>
void set(u8 port, u8 delay, u8 period, u16 buttons) {
    if (port >= ports) return;
    const u32 pad = 0x801ac900 + port * 64;
    write<u8>(pad + 16, delay);
    write<u8>(pad + 17, period);
    write<u16>(pad + 14, buttons);
}

void setRepeating(u8 port, u8 delay, u8 period, u16 buttons) { set<2>(port, delay, period, buttons); }

// Only for the first.
void setRepeatingBroken(u8 port, u8 delay, u8 period, u16 buttons) { set<1>(port, delay, period, buttons); }

}  // namespace

PORT(0x80185c98, setRepeating, setRepeatingBroken)
