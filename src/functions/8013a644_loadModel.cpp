#include "ported.h"
#include "registry.h"

// 8013a644  s32 loadModel(void* model, const void* file, s16 count, s16 x, s16 y, u32 palette)
//
// Sets up a model from its file. That has the texture first, 256 by 256 texels in 16 colours, which goes to (x, y) in video memory with uploadPage (80165f0ch); at 8000h the colours, of which 256 are uploaded to the palette (uploadColours, 80128df8h); and at 8080h, so within those 256, the shapes, for buildModel (8013a704h),
// which gets the page, the palette and the count, and whose result is returned. So there are 64 colours, and the rest of what is uploaded is the beginning of the shapes.
// Between the two uploads drawSync(0) waits for the first.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 height>
s32 load(u32 model, u32 file, s16 count, s16 x, s16 y, u32 palette) {
    const s16 page = uploadPage(file, 0, 0, x, y, 256, height);
    library::drawSync(0);
    uploadColours(palette, 0, file + 0x8000, 256);
    return buildModel(model, file + 0x8080, count, u32(s32(page)), palette);
}

}  // namespace

s32 game::loadModel(u32 model, u32 file, s16 count, s16 x, s16 y, u32 palette) { return load<256>(model, file, count, x, y, palette); }

namespace {

// Uploads half of the texture.
s32 loadModelBroken(u32 model, u32 file, s16 count, s16 x, s16 y, u32 palette) { return load<128>(model, file, count, x, y, palette); }

}  // namespace

PORT(0x8013a644, loadModel, loadModelBroken)
