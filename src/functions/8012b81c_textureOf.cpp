#include "ported.h"
#include "registry.h"

// 8012b81c  void textureOf(s32 mode, const u16* place, u16* out)
//
// Turns a place in video memory into what a primitive needs for its texture: u, v and the texture page, a halfword each. u is the x within the 64 words of a page, in texels, by scaled (8012b7f4h) with the mode for the kind; v is y modulo 256; and the page has x / 64 in bits 0 to 3, bit 8 of y in bit 4, bit 9 in bit 11, and the mode in bits 7 and 8.
//
// Side effects: those three.

using namespace game;

namespace {

template <u32 modes>
void work(s32 mode, u32 place, u32 out) {
    write<u16>(out, scaled(mode, read<u16>(place) & 0x3f));
    write<u16>(out + 2, read<u8>(place + 2));
    const u32 x = read<u16>(place), y = read<u16>(place + 2);
    write<u16>(out + 4, (mode & modes) << 7 | (y & 0x100) >> 4 | (x & 0x3c0) >> 6 | (y & 0x200) << 2);
}

}  // namespace

void game::textureOf(s32 mode, u32 place, u32 out) { work<3>(mode, place, out); }

namespace {

void textureOfBroken(s32 mode, u32 place, u32 out) { work<0>(mode, place, out); }

}  // namespace

PORT(0x8012b81c, textureOf, textureOfBroken)
