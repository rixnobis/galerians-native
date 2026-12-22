#include "ported.h"
#include "registry.h"

// 80144174  void resetLights(Actor* actor)
//
// Sets up what an actor is lit with, from nothing:
//   +1880h   eight entries of 8 bytes: a word 0 and a halfword -1 at +4
//   +14h     three bytes of 255, a colour, and at +18h three of 40, another: the ones setLights (80144218h) replaces
//   +1ch     three records of 72 bytes, each with three vectors at +0, three colours at +30h, three halfwords at +3ch and three bytes at +42h, going by the way relight (80144348h) uses them. But only one of each
//            in every record is set, number k in record k: the vector 0, 0, 0, the colour 0, 0, 0, the halfword 1 and the byte 0. The others stay as they were. It looks as if one index was meant to be another
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool diagonal>
void reset(u32 actor) {
    for (s32 i = 0; i < 8; i++) {
        write<u32>(actor + 0x1880 + i * 8, 0);
        write<u16>(actor + 0x1884 + i * 8, 0xffff);
    }
    for (s32 i = 0; i < 3; i++) {
        write<u8>(actor + 0x14 + i, 255);
        write<u8>(actor + 0x18 + i, 40);
    }
    for (s32 k = 0; k < 3; k++) {
        const u32 record = actor + 0x1c + k * 72;
        const s32 n = diagonal ? k : 0;
        for (s32 i = 0; i < 3; i++) write<u32>(record + n * 16 + i * 4, 0);
        for (s32 i = 0; i < 3; i++) write<u8>(record + 0x30 + n * 4 + i, 0);
        write<u16>(record + 0x3c + n * 2, 1);
        write<u8>(record + 0x42 + n, 0);
    }
}

}  // namespace

void game::resetLights(u32 actor) { reset<true>(actor); }

namespace {

// Sets the first one of every record.
void resetLightsBroken(u32 actor) { reset<false>(actor); }

}  // namespace

PORT(0x80144174, resetLights, resetLightsBroken)
