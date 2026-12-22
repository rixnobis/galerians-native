#include "ported.h"
#include "registry.h"

// 8013294c  void drawThing(Part* parts, s16 count, s32 depth, u32 separate)
//
// Draws the parts of a thing that isn't an actor, 244 bytes each, the way drawActor (801321dch) does it, with these differences:
//   the parts start where the first argument says, there are as many as the second says, and the first one is drawn too
//   the entry of the ordering table is one further for each part, starting with the one after the depth
//   each part has its own matrix and place only when the fourth argument isn't zero; otherwise all of them have those of the first
//   the light matrix is always made and the colours are always done
//
// Side effects: those of drawActor. Returns nothing.

using namespace game;

namespace {

template <s32 first>
void draw(u32 parts, s16 count, s32 depth, u32 separate) {
    keepWorkingMemory();
    for (s32 i = 0; i < count; i++) {
        const u32 part = parts + i * 244;
        drawPart(part, separate ? part : parts, drawnBuffer().table() + (depth + first + i) * 4, true);
    }
    restoreWorkingMemory();
}

}  // namespace

void game::drawThing(u32 parts, s16 count, s32 depth, u32 separate) { draw<1>(parts, count, depth, separate); }

namespace {

// Starts with the entry of the depth itself.
void drawThingBroken(u32 parts, s16 count, s32 depth, u32 separate) { draw<0>(parts, count, depth, separate); }

}  // namespace

PORT(0x8013294c, drawThing, drawThingBroken)
