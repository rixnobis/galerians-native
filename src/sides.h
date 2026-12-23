// Drawing a list of shapes seen from either side. The original has this four times, for squares and triangles and for both with a colour for each corner.
#pragma once

#include "mesh.h"

namespace sides {

using namespace guest;

// size: of a shape, with its primitive for each buffer and its corners. step: from one corner to the next in the primitive.
struct Kind {
    u32 count, size, primitive, step, length;
};

inline bool isInside(u32 point, s32 width, s32 height) {
    const s32 x = s16(point), y = s32(point) >> 16;
    return x >= 0 && x < width && y >= 0 && y < height;
}

inline void draw(const Kind& kind, u32 list, u32 table, s32 shift, s32 buffer, s32 onlyVisible, s16 width, s32 height, s32 strict) {
    using namespace mesh;
    const u32 bad = strict ? 0x60000 : 0x40000, own = buffer ? kind.primitive : 0;
    const bool isSquare = kind.count == 4;
    s32 left = read<u16>(list);
    if (!left) return;
    u32 corners = list + 4 + kind.primitive * 2;
    for (u32 i = 0; i < 3; i++) loadPoint(i, corners + i * 8);
    for (; left; left--, corners += kind.size) {
        if (isSquare) loadPoint(0, corners);
        gte::command(c_projectThree);
        const u32 flags = gte::control(31), next = corners + kind.size;
        loadPoint(0, isSquare ? corners + 24 : next);
        loadPoint(1, next + 8);
        loadPoint(2, next + 16);
        if (flags & bad) continue;
        u32 points[4] = {gte::data(12), gte::data(13), gte::data(14)};
        if (isSquare) {
            gte::command(c_projectOne);
            points[3] = gte::data(14);
        }
        bool isSeen = !onlyVisible;
        for (u32 i = 0; i < kind.count; i++) isSeen = isSeen || isInside(points[i], width, height);
        if (!isSeen) continue;
        gte::command(isSquare ? c_depthOfFour : c_depthOfThree);
        const u32 primitive = corners - kind.primitive * 2 + own;
        for (u32 i = 0; i < kind.count; i++) write<u32>(primitive + 8 + i * kind.step, points[i]);
        link(primitive & 0x00ffffff, table + (s32(gte::data(7)) >> (shift & 31)) * 4, kind.length);
    }
}

// Draws the four lists of a model, each with a function of its own, where the matrix on top of the stack says. See drawModel, 8018b52ch.
struct How {
    u32 functions[4];
    s32 bits, onlyVisible, width, height;
};

inline void drawAll(const How& how, Ptr<u32> model, s32 nearer) {
    const Ref<u32> camera(0x801eb574), top(0x801eb560), work(0x801eb56c);
    mesh::compose(camera, top, work);
    mesh::loadNine(0, work);
    mesh::loadPlace(work);
    const u32 table = read<u32>(read<u32>(0x801eb578) + 112) + nearer * 4;
    for (u32 i = 0; i < 4; i++) {
        if (read<u16>(model[i])) call(how.functions[i], u32(model[i]), table, how.bits, read<u32>(0x801e258c), how.onlyVisible, how.width, how.height, 1);
    }
}

}  // namespace sides
