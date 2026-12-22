#include "ported.h"
#include "registry.h"

// 80128a58  s16 uploadPackedPicture(const void* packed, u16 palette, s16 count, PictureInfo* out)
//
// uploadPictureAsIs (80128c0ch) for a picture that is packed: unpack (80133790h) puts it at the address in the word at 8019131ch first. The information gets an eighth halfword, the kind of the picture.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 kindBits>
s16 show(u32 packed, u16 palette, s16 count, u32 out) {
    unpack(Ptr<u8>(packed), Ptr<u8>(read<u32>(0x8019131c)));
    const u32 file = read<u32>(0x8019131c), pixels = pixelsOf(file);
    const u32 page = uploadPicture(file, read<s16>(pixels + 4), read<s16>(pixels + 6), palette, count);
    if (out) write<u16>(out + 14, read<u32>(file + 4) & kindBits);
    return pictureInfo(file, page, out);
}

}  // namespace

s16 game::uploadPackedPicture(u32 packed, u16 palette, s16 count, u32 out) { return show<3>(packed, palette, count, out); }

namespace {

// Has the bit for the colours in the kind.
s16 uploadPackedPictureBroken(u32 packed, u16 palette, s16 count, u32 out) { return show<11>(packed, palette, count, out); }

}  // namespace

PORT(0x80128a58, uploadPackedPicture, uploadPackedPictureBroken)
