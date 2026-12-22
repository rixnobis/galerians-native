#include "effects.h"
#include "registry.h"

// 80133440  void drawShapes(const Matrix* place, void* shapes, s32 depth)
//
// Draws one part, without light: what drawActor (801321dch) does for each of its own, with the difference that where the part is comes as a matrix of 32 bytes, and the working memory is the one the word at 801eb568h points to, which isn't kept.
// Clears that memory up to the end of the scratchpad, copies the matrix to where the word at 801eb56ch points, puts it together with the view, at the address in the word at 801eb574h, and loads that into the GTE. Then it fills in the four lots from +20h of the shapes on and has 8018da4ch do the drawing, into the entry of the ordering table with the number given.
// That function keeps the ten registers of its caller at the start of the working memory while it works, and they stay there.
//
// Side effects: those, in the GTE as well. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 squareSize>
void draw(u32 place, u32 shapes, s32 depth) {
    const u32 memory = read<u32>(0x801eb568), result = read<u32>(0x801eb56c);
    for (u32 at = memory; at <= 0x1f8003fe; at += 4) write<u32>(at, 0);
    const u32 table = tableEntry(depth);
    for (u32 i = 0; i < 32; i += 4) write<u32>(result + i, read<u32>(place + i));
    combineInto(read<u32>(0x801eb574), place, place + 20, result);
    library::setRotation(result);
    library::setTranslation(result);
    const u32 lots = shapes + 32, set = read<u32>(0x801e258c);
    const u32 sizes[4] = {40, 32, squareSize, 40};
    write<u32>(lots, memory + 52);
    for (u32 k = 0; k < 4; k++) write<u32>(lots + 8 + k * 24, read<u32>(shapes + k * 4) + set * sizes[k] + 4);
    call(0x8018da4c, lots, memory + 52, table, memory);
    // That one keeps its caller's registers at the start of the working memory, and never clears them. In the original the first of them has this address in it.
    write<u32>(memory, result);
}

void drawShapes(u32 place, u32 shapes, s32 depth) { draw<52>(place, shapes, depth); }

// Has the second set of the third kind too close.
void drawShapesBroken(u32 place, u32 shapes, s32 depth) { draw<48>(place, shapes, depth); }

}  // namespace

PORT(0x80133440, drawShapes, drawShapesBroken)
