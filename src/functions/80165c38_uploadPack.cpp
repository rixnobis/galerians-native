#include "ported.h"
#include "registry.h"

// 80165c38  void uploadPack(const void* pack, u16 count, const u32* palettes, u16 colours, PictureInfo* out)
//
// Puts the pictures of a pack into video memory, each with uploadPackedPicture (80128a58h) and DrawSync(0) after it. The pack has how many there are, a word, and then 8 bytes for each, whose first word is how far from the start of the pack it is; a count that isn't zero is taken instead.
// Each has its palette, the low half of a word in the list; the number of colours is the same for all; and what it tells about each picture goes to 16 bytes in the last argument.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 apart>
void uploadAll(u32 pack, u16 count, u32 palettes, u16 colours, u32 out) {
    const u32 pictures = count ? count : read<u32>(pack);
    for (u32 i = 0; i < pictures; i++) {
        uploadPackedPicture(pack + read<u32>(pack + 4 + i * 8), read<u16>(palettes + i * 4), colours, out + i * apart);
        library::drawSync(0);
    }
}

void uploadPack(u32 pack, u16 count, u32 palettes, u16 colours, u32 out) { uploadAll<16>(pack, count, palettes, colours, out); }

// Leaves the last halfword of each out.
void uploadPackBroken(u32 pack, u16 count, u32 palettes, u16 colours, u32 out) { uploadAll<14>(pack, count, palettes, colours, out); }

}  // namespace

PORT(0x80165c38, uploadPack, uploadPackBroken)
