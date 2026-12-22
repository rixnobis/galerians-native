#include "ported.h"
#include "registry.h"

// 80120620  void prepareTiles(u32* sprites, s16 count)
//
// Makes textured rectangles of any size out of the 20 bytes each has: length 4, code 64h, the texture taken as it is, with SetShadeTex, and a colour of 128 each that so has no part in it. There are two for each one counted, one after the other: one for each of the two frames in turn, or, for queueWide (801206e8h), the two halves.
//
// Side effects: those bytes. Returns nothing.

using namespace game;

namespace {

template <s32 asItIs>
void prepare(u32 sprites, s16 count) {
    for (s32 i = 0; i < count * 2; i++, sprites += 20) {
        write<u8>(sprites + 3, 4);
        write<u8>(sprites + 7, 0x64);
        library::setShadeTexture(sprites, asItIs);
        for (u32 k = 4; k < 7; k++) write<u8>(sprites + k, 128);
    }
}

void prepareTiles(u32 sprites, s16 count) { prepare<1>(sprites, count); }

void prepareTilesBroken(u32 sprites, s16 count) { prepare<0>(sprites, count); }

}  // namespace

PORT(0x80120620, prepareTiles, prepareTilesBroken)
