#include "ported.h"
#include "registry.h"

// 801889a8  u32 unpackPlainModel(const u16* data, u32 to, u32* model, u16 first, u16 second)
//
// An older way to make a model out of the one in a file, see unpackModel (80188e24h), without normals. The first part, squares, and the second, triangles, are the same, with a primitive for both buffers and the corners, except for what else is written into a shape.
// Of the two shaded parts only the word with their number and 13h or 12h is written, without any shapes, each number in the halfword behind the one before in the file. So a file has none of them. The addresses of the four go to the third argument, and what is returned is the end.
//
// Into a square go: the fourth argument behind the first corner, the fifth behind the second, and behind the third the part of the texture it is in, by 80188990h, from the middle between the first and the second corner across and between the first and the third down. In both primitives that is also in the halfword at +30, for groupPrimitives (80188198h).
// With a triangle the original goes wrong. The fourth argument is behind the first corner, but the other two go to where they would be if the word with the number of triangles were a square: at +94 and +102 from there, in every triangle before its primitives are written. That is in the second triangle and the third, whose first word can get a wrong length by that. The halfword at +30 is right.
//
// 80188990  u32 partOfTexture(u8 x, u32 y)
//
// Which of 16 parts, 64 by 64: bits 6 and 7 of the first argument, and of the second above them.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 bits>
u32 part(u8 x, u32 y) { return (x >> 6) + (y >> bits & 12); }
u32 partOfTexture(u8 x, u32 y) { return part<4>(x, y); }
u32 partOfTextureBroken(u8 x, u32 y) { return part<5>(x, y); }

// Returns the part of the texture it is in. extra: what the last two things go behind, a square or what is taken for one.
void unpackShape(Ptr<u16> data, u32 shape, u32 corners, u32 size, u8 length, u8 code, u32 extra, u16 first, u16 second) {
    const Ptr<u16> out{shape + size * 2};
    for (u32 i = 0; i < corners * 3; i++) out[i / 3 * 4 + i % 3] = u16(data[i]);
    const Ptr<u8> places{(data + corners * 3).address()};
    out[3] = first;
    write<u16>(extra + 94, second);
    const u16 where = call<u32>(0x80188990, (places[0] + places[2]) >> 1, (places[1] + places[5]) >> 1);
    write<u16>(extra + 102, where);
    for (u32 buffer = 0; buffer < 2; buffer++) {
        const u32 primitive = shape + buffer * size;
        write<u8>(primitive + 3, length);
        write<u8>(primitive + 7, code);
        for (u32 i = 0; i < corners * 2; i++) write<u8>(primitive + 12 + i / 2 * 8 + i % 2, places[i]);
        for (u32 i = 4; i < 7; i++) write<u8>(primitive + i, 128);
        write<u16>(primitive + 30, where);
    }
}

template <bool right>
u32 unpack(Ptr<u16> data, u32 to, Ptr<u32> model, u16 first, u16 second) {
    u16 count = data[0];
    data = data + 1;
    model[0] = to;
    write<u32>(to, count | 0x110000);
    to += 4;
    for (u32 i = 0; i < count; i++, to += 112, data = data + 16) unpackShape(data, to, 4, 40, 9, 0x2c, to, first, second);
    count = data[0];
    data = data + 1;
    model[1] = to;
    const u32 list = to;
    write<u32>(to, count | 0x100000);
    to += 4;
    for (u32 i = 0; i < count; i++, to += 88, data = data + 12) unpackShape(data, to, 3, 32, 7, 0x24, right ? to - 16 : list, first, second);
    model[2] = to;
    write<u32>(to, data[0] | 0x130000);
    model[3] = to + 4;
    write<u32>(to + 4, data[1] | 0x120000);
    return to + 8;
}

u32 unpackPlainModel(Ptr<u16> data, u32 to, Ptr<u32> model, u16 first, u16 second) { return unpack<false>(data, to, model, first, second); }

// Without the mistake.
u32 unpackPlainModelBroken(Ptr<u16> data, u32 to, Ptr<u32> model, u16 first, u16 second) { return unpack<true>(data, to, model, first, second); }

}  // namespace

PORT(0x80188990, partOfTexture, partOfTextureBroken)
PORT(0x801889a8, unpackPlainModel, unpackPlainModelBroken)
