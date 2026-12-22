#include "ported.h"
#include "registry.h"

// 8013a93c  s32 loadItem(Part* parts, const void* file, s16 count, s16 x, s16 y, u32 palette, const u8* blended)
//
// loadModel (8013a644h) with buildItem (8013aa0ch) in the place of buildModel, and so with one argument more, the list of which parts are blended.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 height>
s32 load(u32 model, u32 file, s16 count, s16 x, s16 y, u32 palette, u32 blended) {
    const s16 page = uploadPage(file, 0, 0, x, y, 256, height);
    library::drawSync(0);
    uploadColours(palette, 0, file + 0x8000, 256);
    return buildItem(model, file + 0x8080, count, page, palette, blended);
}

}  // namespace

s32 game::loadItem(u32 parts, u32 file, s16 count, s16 x, s16 y, u32 palette, u32 blended) { return load<256>(parts, file, count, x, y, palette, blended); }

namespace {

// Uploads half of the texture.
s32 loadItemBroken(u32 parts, u32 file, s16 count, s16 x, s16 y, u32 palette, u32 blended) { return load<128>(parts, file, count, x, y, palette, blended); }

}  // namespace

PORT(0x8013a93c, loadItem, loadItemBroken)
