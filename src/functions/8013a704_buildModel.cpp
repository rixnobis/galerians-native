#include "ported.h"
#include "registry.h"

// 8013a704  s32 buildModel(void* model, const u16* data, s16 count, u16 page, u16 palette)
//
// Builds the primitives of a model, part by part, from the data of its shapes, in memory that starts where the last block starts, the word at 80192f68h. That goes through halve (8013a14ch) first, and what it returns is written back.
// The parts are 244 bytes apart, and what is filled in here starts at +10h of the model for the first. For each the data has a halfword, the number of its palette, and then the shapes, which 80188e24h turns into primitives. That one takes the data, the memory, the part and whether they are
// blended, bit 0 of the halfword at +8 of the model, and returns where it stopped in the memory. Then 8018a8d0h gives them all the texture page, with bits 1 and 2 of the same halfword, how they are blended, at bits 5 and 6 of it, and the palette, its number and the last argument together. Last comes 8018b320h, which fills in
// the four lots drawActor (801321dch) draws from.
// The next part's data is behind four lists, each a halfword with a count and then so many records, of 32, 24, 56 and 42 bytes.
// At the end pushBlock (8013a080h) notes the memory from where the last part ended as a block, and its result is returned.
//
// Side effects: those. Neither the data nor the memory is checked for its end.

using namespace game;

namespace {

template <s32 last>
void buildAllShapes(u32& data, u32& memory, u32 part, u32 blended, u16 page, u32 palette) {
    const u16 number = read<u16>(data);
    data += 2;
    memory = call<u32>(0x80188e24, data, memory, part, blended);
    call(0x8018a8d0, part, page, u16(number + palette));
    for (s32 size : {32, 24, 56, last}) data += 2 + read<u16>(data) * size;
}

}  // namespace

void game::buildShapes(u32& data, u32& memory, u32 part, u32 blended, u16 page, u32 palette) { buildAllShapes<42>(data, memory, part, blended, page, palette); }
void game::buildPart(u32& data, u32& memory, u32 part, u32 blended, u16 page, u32 palette) {
    buildShapes(data, memory, part, blended, page, palette);
    library::sortShapes(part);
}

namespace {

template <u32 modeBits>
s32 buildAll(u32 model, u32 data, s16 count, u32 page, u32 palette) {
    u32 memory = halve(read<u32>(0x80192f68));
    write<u32>(0x80192f68, memory);
    for (s32 i = 0; i < count; i++) {
        const u16 mode = read<u16>(model + 8);
        buildPart(data, memory, model + 16 + i * 244, mode & 1, page | (mode & modeBits) << 4, palette);
    }
    return pushBlock(memory);
}

}  // namespace

s32 game::buildModel(u32 model, u32 data, s16 count, u32 page, u32 palette) { return buildAll<6>(model, data, count, page, palette); }

namespace {

// Only half of how they are blended.
s32 buildModelBroken(u32 model, u32 data, s16 count, u32 page, u32 palette) { return buildAll<2>(model, data, count, page, palette); }

}  // namespace

PORT(0x8013a704, buildModel, buildModelBroken)
