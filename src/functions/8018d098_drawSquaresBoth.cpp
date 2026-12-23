#include "sides.h"
#include "registry.h"

// 8018d098  void drawSquaresBoth(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict)
//
// Draws the shapes of a list, quadrilaterals, like drawSquares (8018c898h), but from whichever side they are seen: it doesn't look at NCLIP, and doesn't use it. 112 bytes for each shape, 40 for a primitive, in which the corners are 8 bytes apart, and the length 9.
// The first three corners go through the GTE together. When they are too far away or too near, the fourth isn't tried, though it is loaded already, with the second and the third of the next shape. The depth is by AVSZ4. Everything else, what is too far or too near, what is on the screen, and where it goes in the table, is as described there.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

constexpr sides::Kind c_kind{4, 112, 40, 8, 0x09000000};

void drawSquaresBoth(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict) {
    sides::draw(c_kind, list, table, 14 - bits, buffer, onlyVisible, width, height, strict);
}

// Into an entry twice as far away.
void drawSquaresBothBroken(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict) {
    sides::draw(c_kind, list, table, 13 - bits, buffer, onlyVisible, width, height, strict);
}

}  // namespace

PORT(0x8018d098, drawSquaresBoth, drawSquaresBothBroken)
