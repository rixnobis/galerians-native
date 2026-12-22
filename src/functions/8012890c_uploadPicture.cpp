#include "ported.h"
#include "registry.h"

// 8012890c  u16 uploadPicture(const Picture* file, s16 x, s16 y, u16 palette, s16 count)
//
// Puts a picture into video memory, at (x, y) and not where the file says, and returns its texture page, as uploadPage (80165f0ch) does. The file looks like Sony's TIM: at +4 the kind, in bits 0 and 1, and in bit 3 whether it has colours; the block with them at +8, its length first; and behind that one the block with the texels:
// x, y, width in words of video memory, and height at +4 to +0ah, and the texels at +0ch.
// Kinds 0 and 1 are the ones with 16 and 256 colours: the first colours, as many as the count says, from +14h on, go to the palette, with uploadColours (80128df8h), and the width is given in texels, 4 or 2 for each word. Kinds 2 and 3 only have the texels uploaded, with the kind for the mode. For 3 the library has no width and uploads as many as its stack happens to say, so there should be none.
// A file without the bit for colours isn't uploaded at all, whatever its kind, and what is returned then is left over in a register.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 perWord>
u32 show(u32 file, s16 x, s16 y, u16 palette, s16 count) {
    const u32 flags = read<u32>(file + 4), pixels = pixelsOf(file);
    const s32 kind = flags & 3;
    if (!(flags & 8)) return 0;
    if (kind < 2) uploadColours(palette, 0, file + 20, count);
    const s32 width = read<s16>(pixels + 8) * (kind == 0 ? 4 : kind == 1 ? perWord : 1);
    return uploadPage(pixels + 12, kind, 0, x, y, width, read<s16>(pixels + 10));
}

}  // namespace

u32 game::uploadPicture(u32 file, s16 x, s16 y, u16 palette, s16 count) { return show<2>(file, x, y, palette, count); }

namespace {

// Shows only half of one with 256 colours.
u32 uploadPictureBroken(u32 file, s16 x, s16 y, u16 palette, s16 count) { return show<1>(file, x, y, palette, count); }

}  // namespace

PORT(0x8012890c, uploadPicture, uploadPictureBroken)
