#include "ported.h"
#include "registry.h"

// 80128728  u16 uploadPackedPictureTo(const u8* packed, s16 x, s16 y, u16 palette, s16 count, u16* out)
//
// uploadPackedPicture (80128a58h) for a place that is given and not the picture's own: unpack (80133790h) to the address in the word at 8019131ch, the first colours to the palette with uploadColours (80128df8h) for the kinds 0 and 1, by the low two bits of the word at +4, and the texels to (x, y) with uploadPage (80165f0ch), 4 or 2 texels wide for each word for these kinds.
// Without bit 3 of that word, so without colours, nothing is uploaded, and the page is what is left in a register of the caller's. The port has 0 there, and no test for it.
// When the last argument isn't zero eight halfwords go there: the page, x, y, width and height, the two at +0ch and +0eh of the picture, which is where its colours would go, and the kind. Returns the page.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <s32 perWord>
u16 upload(u32 packed, s16 x, s16 y, u16 palette, s16 count, u32 out) {
    unpack(Ptr<u8>(packed), Ptr<u8>(read<u32>(0x8019131c)));
    const u32 picture = read<u32>(0x8019131c), pixels = picture + read<u32>(picture + 8) + 8;
    const s32 kind = read<u32>(picture + 4) & 3;
    u16 page = 0;
    if (read<u32>(picture + 4) & 8) {
        if (kind < 2) uploadColours(palette, 0, picture + 20, count);
        const s32 width = read<s16>(pixels + 8);
        page = uploadPage(pixels + 12, kind, 0, x, y, kind == 0 ? width * perWord : kind == 1 ? width * 2 : width, read<s16>(pixels + 10));
    }
    if (out) {
        const u16 values[] = {page, u16(x), u16(y), read<u16>(pixels + 8), read<u16>(pixels + 10), read<u16>(picture + 12), read<u16>(picture + 14), u16(kind)};
        for (u32 i = 0; i < 8; i++) write<u16>(out + i * 2, values[i]);
    }
    return page;
}

u16 uploadPackedPictureTo(u32 packed, s16 x, s16 y, u16 palette, s16 count, u32 out) { return upload<4>(packed, x, y, palette, count, out); }

// Too small for kind 0.
u16 uploadPackedPictureToBroken(u32 packed, s16 x, s16 y, u16 palette, s16 count, u32 out) { return upload<2>(packed, x, y, palette, count, out); }

}  // namespace

PORT(0x80128728, uploadPackedPictureTo, uploadPackedPictureToBroken)
