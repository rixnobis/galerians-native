#include "sides.h"
#include "registry.h"

// 8018cec8  void drawShadedTrianglesBoth(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict)
//
// Draws the shapes of a list, triangles with a colour for each corner, like drawShadedTriangles (8018c6b8h), but from whichever side they are seen: it doesn't look at NCLIP, and doesn't use it. 104 bytes for each shape, 40 for a primitive, in which the corners are 12 bytes apart, and the length 9.
// The corners of the next shape are loaded right behind RTPT. The depth is by AVSZ3. Everything else, what is too far or too near, what is on the screen, and where it goes in the table, is as described there.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

constexpr sides::Kind c_kind{3, 104, 40, 12, 0x09000000};

void drawShadedTrianglesBoth(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict) {
    sides::draw(c_kind, list, table, 14 - bits, buffer, onlyVisible, width, height, strict);
}

// Into an entry twice as far away.
void drawShadedTrianglesBothBroken(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict) {
    sides::draw(c_kind, list, table, 13 - bits, buffer, onlyVisible, width, height, strict);
}

}  // namespace

PORT(0x8018cec8, drawShadedTrianglesBoth, drawShadedTrianglesBothBroken)
