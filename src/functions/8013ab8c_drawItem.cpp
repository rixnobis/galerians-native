#include "ported.h"
#include "registry.h"

// 8013ab8c  void drawItem(Part* parts, s16 count, s16 angle, s32 percent)
//
// Draws something made of parts for itself, with its own light: by its use one of the things in the menu, turning. The colour is 255 of each and the light that is everywhere 40, and of the three lights only the first is on, 128 of each from (100, 0, 200); the others are set the same.
// On the library's stack of matrices, which is as before at the end, there is nothing but the scale, in percent, and the angle, first around x and then the same around y. The first part is placed by that (placePart, 801457e4h), and then each of them, 244 bytes, goes through 801874c8h and 8018b52ch, from +4 on, the second
// with a 12.
//
// Side effects: those, in the GTE as well. Returns nothing.

using namespace game;

namespace {

template <s32 grey>
void draw(u32 parts, s16 count, s16 angle, s32 percent) {
    library::setColour(255, 255, 255);
    library::setAmbientLight(grey, grey, grey);
    for (s32 i = 0; i < 3; i++) {
        library::setLight(i, 100, 0, 200, 128, 128, 128);
        library::switchLight(i, i == 0);
    }
    library::pushMatrix();
    library::loadMatrix(0);
    library::moveMatrix(0, 0, 0);
    library::scaleMatrix(percent, percent, percent);
    library::turnMatrixAround(angle, 'x');
    library::turnMatrixAround(angle, 'y');
    placePart(0, parts);
    for (s32 i = 0; i < count; i++) {
        const u32 part = parts + i * 244 + 4;
        call(0x801874c8, part);
        call(0x8018b52c, part, 12);
    }
    library::popMatrix();
}

}  // namespace

void game::drawItem(u32 parts, s16 count, s16 angle, s32 percent) { draw<40>(parts, count, angle, percent); }

namespace {

void drawItemBroken(u32 parts, s16 count, s16 angle, s32 percent) { draw<41>(parts, count, angle, percent); }

}  // namespace

PORT(0x8013ab8c, drawItem, drawItemBroken)
