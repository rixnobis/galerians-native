#include "ported.h"
#include "registry.h"

// 80165860  void sendLevels()
//
// Hands the four levels of raiseLevel (801657b8h), the bytes at 801ccb34h, to the library functions 80186428h and 80186448h, and zeroes them. Each pair goes with a number, 0 or 1, the first
// level to the first function and the second to the other one. A pair isn't handed over when its byte at 801ccb38h or 801ccb39h is zero, and none is when the halfword at 801afdf8h is zero;
// they are zeroed all the same. With the levels for the motors of a pad, this is where they go out.
//
// Side effects: the four bytes, and what the library does. Returns nothing.

using namespace game;

namespace {

template <s32 pairs>
void send() {
    const Ptr<u8> levels{0x801ccb34}, connected{0x801ccb38};
    for (s32 i = 0; i < pairs; i++) {
        if (!read<u16>(0x801afdf8) || !connected[i]) continue;
        call(0x80186428, i, u8(levels[i * 2]));
        call(0x80186448, i, u8(levels[i * 2 + 1]));
    }
    for (s32 i = 0; i < 4; i++) levels[i] = 0;
}

}  // namespace

void game::sendLevels() { send<2>(); }

namespace {

// Forgets the second pad.
void sendLevelsBroken() { send<1>(); }

}  // namespace

PORT(0x80165860, sendLevels, sendLevelsBroken)
