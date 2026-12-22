// The flames of the game: pictures of 32 by 32 texels, eight of them, four to a row from (0, 64) on in texture page 42, on quadrilaterals of 40 bytes.
#pragma once

#include "effects.h"

namespace game {

inline void setFlame(u32 flame) {
    setBlended(flame, 9, 44);
    write<u16>(flame + 22, 42);
    write<u16>(flame + 14, 32192);
}

// With the place on the screen in two halfwords at an address, and how far to the left of it and above it the flame begins.
inline void placeFlame(u32 flame, u32 onScreen, s32 left, s32 up, s32 width, s32 height, s32 picture) {
    for (u32 k = 0; k < 4; k++) {
        write<u16>(flame + 8 + k * 8, read<u16>(onScreen) - left + (k & 1 ? width : 0));
        write<u16>(flame + 10 + k * 8, read<u16>(onScreen + 2) - up + (k & 2 ? height : 0));
        write<u8>(flame + 12 + k * 8, picture % 4 * 32 + (k & 1 ? 31 : 0));
        write<u8>(flame + 13 + k * 8, picture / 4 * 32 + 64 + (k & 2 ? 31 : 0));
    }
}

// Three times out of four the next one, else the same again.
inline s32 nextPicture(s32 picture) { return (library::rand() % 4 > 0 ? picture + 1 : picture) % 8; }

}  // namespace game
