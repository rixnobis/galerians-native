#include "ported.h"
#include "registry.h"

// 8013aa0c  s32 buildItem(Part* parts, const u16* data, s16 count, u16 page, u16 palette, const u8* blended)
//
// Builds the primitives of a model like buildModel (8013a704h), with these differences: the parts are at the first argument, and +4 of each is filled in; whether a part is blended is in a list with a byte for each; the texture page is taken as it is; and
// the memory starts at the word at 80191304h, which isn't changed.
// drawItem (8013ab8ch) draws parts like these.
//
// Side effects: those, and pushBlock's (8013a080h), whose result is returned.

using namespace game;

namespace {

template <s32 step>
s32 build(u32 parts, u32 data, s16 count, u16 page, u32 palette, u32 blended) {
    u32 memory = read<u32>(0x80191304);
    for (s32 i = 0; i < count; i++) buildPart(data, memory, parts + i * 244 + 4, read<u8>(blended + i * step), page, palette);
    return pushBlock(memory);
}

}  // namespace

s32 game::buildItem(u32 parts, u32 data, s16 count, u16 page, u32 palette, u32 blended) { return build<1>(parts, data, count, page, palette, blended); }

namespace {

// Blends every part like the first.
s32 buildItemBroken(u32 parts, u32 data, s16 count, u16 page, u32 palette, u32 blended) { return build<0>(parts, data, count, page, palette, blended); }

}  // namespace

PORT(0x8013aa0c, buildItem, buildItemBroken)
