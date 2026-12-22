#include "ported.h"
#include "registry.h"

// 8013b040  void drawFigure()
//
// Draws the figure at 801c15f0h, 28 parts of 244 bytes behind the first, with its own light, the one drawItem (8013ab8ch) sets. On the library's stack of matrices, which is as before at the end, there is the angle in the halfword at 80192f6eh around y, and then the scale in the one at 80192f6ch, in percent.
// Each part is placed by where the one before it is (placePart, 801457e4h). Part 1 comes first, and on it hang four chains: parts 2 to 8, 9 to 15, 16 to 22 and 23 to 28. Then all of them are drawn, each from the matrix it was left with, at +88h: 801874c8h and 8018b52ch, the second with a 12, for what is from +4 on.
//
// Side effects: those, in the GTE as well. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 last>
void draw() {
    const u32 parts = 0x801c15f0;
    library::setColour(255, 255, 255);
    library::setAmbientLight(40, 40, 40);
    for (s32 i = 0; i < 3; i++) {
        library::setLight(i, 100, 0, 200, 128, 128, 128);
        library::switchLight(i, i == 0);
    }
    library::pushMatrix();
    library::loadMatrix(0);
    library::moveMatrix(0, 0, 0);
    library::turnMatrixAround(read<s16>(0x80192f6e), 'y');
    const s16 percent = read<s16>(0x80192f6c);
    library::scaleMatrix(percent, percent, percent);
    placePart(0, parts + 244);
    s32 number = 2;
    for (s32 end : {9, 16, 23, last}) {
        library::pushMatrix();
        for (; number < end; number++) placePart(0, parts + number * 244);
        library::popMatrix();
    }
    library::popMatrix();
    library::pushMatrix();
    for (s32 i = 1; i < 29; i++) {
        const u32 part = parts + i * 244;
        library::loadMatrix(part + 0x88);
        call(0x801874c8, part + 4);
        call(0x8018b52c, part + 4, 12);
    }
    library::popMatrix();
}

void drawFigure() { draw<29>(); }

// Doesn't place the last part.
void drawFigureBroken() { draw<28>(); }

}  // namespace

PORT(0x8013b040, drawFigure, drawFigureBroken)
