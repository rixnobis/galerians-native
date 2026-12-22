#include "ported.h"
#include "registry.h"

// 8016048c  void uploadPalettes(const u32* pack, u16 x, u16 y)
//
// Uploads all pictures of a pack, their number in its first word and then 8 bytes for each, of which the first word is how far from the start of the pack the picture is, in the format TIM. The pixels go to their own place, and the colours not to theirs but in a row: all of them one behind the other in one line, at (x, y), and 16 further right for each picture. That is changed in the pack itself: x, y, width times height, and 1.
// The pixels are uploaded before the colours.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u16 apart>
void uploadAll(u32 pack, u16 x, u16 y) {
    const Stack stack(24);
    const Tim tim{{stack.address()}};
    for (u32 i = 0; i < read<u32>(pack); i++) {
        library::openTim(pack + read<u32>(pack + 4 + i * 8));
        library::readTim(tim.base);
        const Ptr<u16> where{tim.coloursAt()};
        where[0] = x + i * apart;
        where[1] = y;
        where[2] = where[2] * where[3];
        where[3] = 1;
        upload(tim.pixelsAt(), tim.pixels());
        upload(tim.coloursAt(), tim.colours());
    }
}

}  // namespace

void game::uploadPalettes(u32 pack, u16 x, u16 y) { uploadAll<16>(pack, x, y); }

namespace {

// Too far apart.
void uploadPalettesBroken(u32 pack, u16 x, u16 y) { uploadAll<32>(pack, x, y); }

}  // namespace

PORT(0x8016048c, uploadPalettes, uploadPalettesBroken)
