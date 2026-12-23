#include "mesh.h"
#include "registry.h"

// 8018cac8  void drawShadedSquares(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict)
//
// Draws the shapes of a list, quadrilaterals with a texture and a colour for each corner. The list begins with the number of them in a halfword, and has them from +4 on, 136 bytes each: the primitive twice, one for each buffer, 52 bytes, and behind them the corners, 4 times two words. The 4 corners go through the GTE, three at once and then the fourth. A shape isn't drawn when it is seen from behind or from its edge (NCLIP not above 0), nor when the flags of the first
// three corners say that a depth didn't fit, bit 18, and, unless the eighth argument is 0, that something was too near for the division, bit 17. Unless the fifth argument is 0 at least one corner has to be on the screen, whose size is the sixth and seventh argument.
// What is drawn gets its corners into the primitive of the buffer in the fourth argument, from +8 on, every 12 bytes, and goes into the table in the second one, into the entry for its depth, by AVSZ4, shifted right by 14 less the third argument.
// Its first word gets the length 12. The GTE already has the corners of the next shape when one is done, also behind the last one.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

// size: of a shape, with its primitive for each buffer and its corners. step: from one corner to the next in the primitive.
struct Kind {
    u32 size, primitive, corners, step, length;
};

bool isInside(u32 point, s32 width, s32 height) {
    const s32 x = s16(point), y = s32(point) >> 16;
    return x >= 0 && x < width && y >= 0 && y < height;
}

constexpr Kind c_kind{136, 52, 104, 12, 0x0c000000};

template <s32 nearest>
void draw(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict) {
    using namespace mesh;
    const u32 bad = strict ? 0x60000 : 0x40000, own = buffer ? c_kind.primitive : 0;
    const s32 shift = 14 - bits;
    s32 left = read<u16>(list);
    if (!left) return;
    u32 shape = list + 4;
    loadPoint(1, shape + c_kind.corners + 8);
    loadPoint(2, shape + c_kind.corners + 16);
    for (; left; left--, shape += c_kind.size) {
        const u32 corners = shape + c_kind.corners;
        loadPoint(0, corners);
        gte::command(c_projectThree);
        const u32 flags = gte::control(31);
        loadPoint(1, corners + c_kind.size + 8);
        loadPoint(2, corners + c_kind.size + 16);
        gte::command(c_facing);
        loadPoint(0, corners + 24);
        if (s32(gte::data(24)) <= nearest || flags & bad) continue;
        u32 points[4] = {gte::data(12), gte::data(13), gte::data(14)};
        gte::command(c_projectOne);
        points[3] = gte::data(14);
        bool isSeen = !onlyVisible;
        for (const u32 point : points) isSeen = isSeen || isInside(point, width, height);
        if (!isSeen) continue;
        gte::command(c_depthOfFour);
        const u32 primitive = shape + own;
        for (u32 i = 0; i < 4; i++) write<u32>(primitive + 8 + i * c_kind.step, points[i]);
        link(primitive & 0x00ffffff, table + (s32(gte::data(7)) >> (shift & 31)) * 4, c_kind.length);
    }
}

void drawShadedSquares(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict) {
    draw<0>(list, table, bits, buffer, onlyVisible, width, height, strict);
}

// Not when it is nearly seen from its edge either.
void drawShadedSquaresBroken(u32 list, u32 table, s32 bits, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict) {
    draw<200>(list, table, bits, buffer, onlyVisible, width, height, strict);
}

}  // namespace

PORT(0x8018cac8, drawShadedSquares, drawShadedSquaresBroken)
