#include "ported.h"
#include "registry.h"

// 80123a08  void prepareShades()
//
// Prepares 36 textured rectangles of any size, 18 for each of the two frames in turn, 20 bytes each from 801adc98h on: length 4, code 64h, not blended, with the texture coloured, by 96 of each. Zeroes the halfwords at 801ae20ch and 801ae20eh first.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 grey>
void prepare() {
    write<u16>(0x801ae20c, 0);
    write<u16>(0x801ae20e, 0);
    for (u32 sprite = 0x801adc98; sprite < 0x801adc98 + 36 * 20; sprite += 20) {
        write<u8>(sprite + 3, 4);
        write<u8>(sprite + 7, 0x64);
        library::setSemiTrans(sprite, 0);
        library::setShadeTexture(sprite, 0);
        for (u32 k = 4; k < 7; k++) write<u8>(sprite + k, grey);
    }
}

}  // namespace

void game::prepareShades() { prepare<96>(); }

namespace {

void prepareShadesBroken() { prepare<95>(); }

}  // namespace

PORT(0x80123a08, prepareShades, prepareShadesBroken)
