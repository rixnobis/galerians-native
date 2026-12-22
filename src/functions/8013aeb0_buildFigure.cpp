#include "ported.h"
#include "registry.h"

// 8013aeb0  s32 buildFigure(const Actor* actor, const u16* data, s16 count)
//
// buildModel (8013a704h) for the figure at 801c15f0h: builds the primitives of its parts, all but the first, which counts, into memory that starts where the last block starts, the word at 80192f68h, after halve (8013a14ch). How they blend is in the halfword at +6ch of the actor, the texture page in the one at +64h and the palette in the one at +68h. The one difference in what is done is that
// 8018b320h isn't called, so that they are in no lots for drawActor. In the end pushBlock (8013a080h) notes the memory, and its result is returned.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <u32 modeBits>
s32 build(u32 actor, u32 data, s16 count) {
    u32 memory = halve(read<u32>(0x80192f68));
    write<u32>(0x80192f68, memory);
    for (s32 i = 1; i < count; i++) {
        const u16 mode = read<u16>(actor + 0x6c);
        buildShapes(data, memory, 0x801c15f4 + i * 244, mode & 1, read<u16>(actor + 0x64) | (mode & modeBits) << 4, read<u16>(actor + 0x68));
    }
    return pushBlock(memory);
}

}  // namespace

s32 game::buildFigure(u32 actor, u32 data, s16 count) { return build<6>(actor, data, count); }

namespace {

// Only half of how they are blended.
s32 buildFigureBroken(u32 actor, u32 data, s16 count) { return build<2>(actor, data, count); }

}  // namespace

PORT(0x8013aeb0, buildFigure, buildFigureBroken)
