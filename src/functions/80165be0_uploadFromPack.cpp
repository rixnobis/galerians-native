#include "ported.h"
#include "registry.h"

// 80165be0  void uploadFromPack(const void* pack, s32 number, u16 palette, s16 count, PictureInfo* out)
//
// uploadPackedPicture (80128a58h) for a file of a pack (fileIn, 80165bcch), and then waits until the GPU has it, DrawSync(0).
//
// Side effects: those of the two. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 more>
void show(u32 pack, s32 number, u16 palette, s16 count, u32 out) {
    uploadPackedPicture(fileIn(pack, number + more), palette, count, out);
    library::drawSync(0);
}

void uploadFromPack(u32 pack, s32 number, u16 palette, s16 count, u32 out) { show<0>(pack, number, palette, count, out); }

// The next one.
void uploadFromPackBroken(u32 pack, s32 number, u16 palette, s16 count, u32 out) { show<1>(pack, number, palette, count, out); }

}  // namespace

PORT(0x80165be0, uploadFromPack, uploadFromPackBroken)
