// What the two functions have in common that set up the two buffers the picture is drawn in: 120 bytes each at 801ac9b8h, 92 with how to draw, 20 with how to show, and the address of the ordering table at +112.
#pragma once

#include "ported.h"

namespace screens {

using namespace guest;

constexpr u32 c_buffers = 0x801ac9b8;

inline void setUpBoth(u8 background) {
    // The words from 80193e20h on: where the two are, across and down, how large, and where the picture is on the screen and how high.
    const Ptr<s32> across{0x80193e20}, down{0x80193e28};
    const s32 width = read<s32>(0x80193e30), screenTop = read<s32>(0x80193e38), height = read<s32>(0x80193e3c);
    // What is shown is the one that isn't drawn.
    for (u32 i = 0; i < 2; i++) call(0x8018d4d8, c_buffers + i * 120, s32(across[i]), s32(down[i]), width, height);
    for (u32 i = 0; i < 2; i++) call(0x8018d598, c_buffers + i * 120 + 92, s32(across[1 - i]), s32(down[1 - i]), width, height);
    for (u32 i = 0; i < 2; i++) {
        const u32 buffer = c_buffers + i * 120;
        write<u16>(buffer + 102, screenTop);
        write<u16>(buffer + 106, height);
        write<u8>(buffer + 23, 0);
        write<u8>(buffer + 24, background);
    }
}

}  // namespace screens
