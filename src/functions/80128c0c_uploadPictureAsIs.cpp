#include "ported.h"
#include "registry.h"

// 80128c0c  s16 uploadPictureAsIs(const Picture* file, u16 palette, s16 count, PictureInfo* out)
//
// uploadPicture (8012890ch) at the place the file has for it. Unless the last argument is null, seven halfwords are left there: the texture page, x, y, the width in words and the height of the texels, and the ones at +0ch and +0eh of the file, which are the place of the colours in a TIM. The page is returned, too, with a sign.
//
// Side effects: those.

using namespace game;

namespace {

}  // namespace

s16 game::pictureInfo(u32 file, u16 page, u32 out) {
    if (!out) return page;
    write<u16>(out, page);
    for (u32 i = 0; i < 4; i++) write<u16>(out + 2 + i * 2, read<u16>(pixelsOf(file) + 4 + i * 2));
    write<u16>(out + 10, read<u16>(file + 12));
    write<u16>(out + 12, read<u16>(file + 14));
    return page;
}

namespace {

}  // namespace

s16 game::uploadPictureAsIs(u32 file, u16 palette, s16 count, u32 out) {
    const u32 pixels = pixelsOf(file);
    return pictureInfo(file, uploadPicture(file, read<s16>(pixels + 4), read<s16>(pixels + 6), palette, count), out);
}

namespace {

// Has x and y the wrong way round.
s16 uploadPictureAsIsBroken(u32 file, u16 palette, s16 count, u32 out) {
    const u32 pixels = pixelsOf(file);
    return pictureInfo(file, uploadPicture(file, read<s16>(pixels + 6), read<s16>(pixels + 4), palette, count), out);
}

}  // namespace

PORT(0x80128c0c, uploadPictureAsIs, uploadPictureAsIsBroken)
