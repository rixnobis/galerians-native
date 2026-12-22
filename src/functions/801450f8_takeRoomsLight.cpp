#include "ported.h"
#include "registry.h"

// 801450f8  void takeRoomsLight(Actor* actor)
//
// Gives an actor the two colours of the room, as setLights (80144218h) does for all of them: the three bytes at 801c7a78h to +14h, and those at 801c7a80h to +18h.
//
// Side effects: those six bytes. Returns nothing.

using namespace game;

namespace {

template <u32 second>
void take(u32 actor) {
    for (u32 i = 0; i < 3; i++) write<u8>(actor + 0x14 + i, read<u8>(0x801c7a78 + i));
    for (u32 i = 0; i < 3; i++) write<u8>(actor + 0x18 + i, read<u8>(second + i));
}

void takeRoomsLight(u32 actor) { take<0x801c7a80>(actor); }

// The first colour twice.
void takeRoomsLightBroken(u32 actor) { take<0x801c7a78>(actor); }

}  // namespace

PORT(0x801450f8, takeRoomsLight, takeRoomsLightBroken)
