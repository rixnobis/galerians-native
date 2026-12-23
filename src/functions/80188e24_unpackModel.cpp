#include "ported.h"
#include "registry.h"

// 80188e24  u32 unpackModel(const u16* data, u32 to, u32* model, s32 blended)
//
// Makes a model that can be drawn and lit (drawModel, 8018b52ch, and lightModel, 801874c8h) out of the one in a file. It is written to the second argument, one thing behind the other, and the end of it is returned. The third has the eight addresses.
//
// The file has four parts, for squares, triangles, shaded squares and shaded triangles. Each begins with how many there are, in a halfword. A shape has the three coordinates of each corner, in halfwords, then two bytes for each, where it is in the texture, and those that are shaded have the three numbers of a normal for each corner behind that.
// What becomes of a part is a word with the number and 11h, 10h, 13h or 12h in the high half, and then for each shape the primitive for both buffers, of 40, 32, 52 and 40 bytes, and the corners, 8 bytes each. Of a corner only the first three halfwords are written, and of a primitive the length at +3, which is 9, 7, 12 or 9, the code at +7, 2ch, 24h, 3ch or 34h, and 2 more when the last argument isn't 0, for something one can see through,
// the colour 128, 128, 128 from +4 on, and the place in the texture from +12 on. With one colour the places are 8 bytes apart. With one for each corner they and the colours are 12 bytes apart.
//
// Then come the four lists of normals. Each has their number in a word, which is written last, and 16 bytes for each normal: what the library's VectorNormalS (8017794ch) makes of it, a halfword that is 0, and the addresses of the colour in both primitives.
// Those that are shaded have the normals from the file, each number a halfword without its sign in a word, one for each corner. The others get one for the shape: the first corner less the second, and the second less the third, are all six divided by one more than a 150th of the largest of them without their signs, toward zero, and go through crossProduct (8018c1d4h).
//
// Side effects: those, and what is left in the GTE.

using namespace game;

namespace {

struct Kind {
    u32 corners, primitive, step;
    u8 length, code;
    u32 mark;

    u32 size() const { return primitive * 2 + corners * 8; }
    bool isShaded() const { return step == 12; }
    // From one shape to the next in the file, in halfwords.
    u32 inFile() const { return corners * (isShaded() ? 7 : 4); }
};
constexpr Kind c_kinds[] = {{4, 40, 8, 9, 0x2c, 0x110000}, {3, 32, 8, 7, 0x24, 0x100000}, {4, 52, 12, 12, 0x3c, 0x130000}, {3, 40, 12, 9, 0x34, 0x120000}};

void buildShape(const Kind& kind, Ptr<u16> data, u32 shape, bool blended) {
    const Ptr<u16> corners{shape + kind.primitive * 2};
    for (u32 i = 0; i < kind.corners; i++) {
        for (u32 k = 0; k < 3; k++) corners[i * 4 + k] = data[i * 3 + k];
    }
    const Ptr<u16> places = data + kind.corners * 3;
    for (u32 buffer = 0; buffer < 2; buffer++) {
        const u32 primitive = shape + buffer * kind.primitive;
        write<u8>(primitive + 3, kind.length);
        write<u8>(primitive + 7, kind.code | (blended ? 2 : 0));
        for (u32 i = 0; i < kind.corners; i++) {
            const u16 place = places[i];
            write<u8>(primitive + 12 + i * kind.step, place);
            write<u8>(primitive + 13 + i * kind.step, place >> 8);
            if (i && !kind.isShaded()) continue;
            for (u32 k = 0; k < 3; k++) write<u8>(primitive + 4 + i * kind.step + k, 128);
        }
    }
}

// What is at right angles to a shape, by its first three corners.
template <s32 part>
void faceOf(Ptr<s16> corners, u32 out) {
    s32 sides[6], largest = 0;
    for (u32 i = 0; i < 6; i++) {
        const u32 at = i / 3 * 4 + i % 3;
        sides[i] = corners[at] - corners[at + 4];
        const s32 length = sides[i] < 0 ? -sides[i] : sides[i];
        if (length > largest) largest = length;
    }
    const Stack vectors(32);
    const Ptr<s32> both{vectors.address()};
    for (u32 i = 0; i < 6; i++) both[i / 3 * 4 + i % 3] = sides[i] / (largest / part + 1);
    call(0x8018c1d4, both, both + 4, out);
}

template <s32 part>
u32 build(Ptr<u16> data, u32 to, Ptr<u32> model, s32 blended) {
    Ptr<u16> shapes[4];
    for (u32 i = 0; i < 4; i++) {
        const Kind& kind = c_kinds[i];
        const u16 count = data[0];
        shapes[i] = data = data + 1;
        model[i] = to;
        write<u32>(to, count | kind.mark);
        to += 4;
        for (u32 k = 0; k < count; k++) {
            buildShape(kind, data, to, blended);
            data = data + kind.inFile();
            to += kind.size();
        }
    }
    const Stack number(16);
    const Ptr<u32> normal{number.address()};
    for (u32 i = 0; i < 4; i++) {
        const Kind& kind = c_kinds[i];
        const u32 list = to, each = kind.isShaded() ? kind.corners : 1;
        model[4 + i] = list;
        to += 4;
        u32 shape = model[i] + 4;
        const u16 count = read<u16>(model[i]);
        for (u32 k = 0; k < count; k++) {
            for (u32 corner = 0; corner < each; corner++) {
                if (kind.isShaded()) {
                    const Ptr<u16> from = shapes[i] + k * kind.inFile() + kind.corners * 4 + corner * 3;
                    for (u32 n = 0; n < 3; n++) normal[n] = from[n];
                } else {
                    faceOf<part>(Ptr<s16>(shape + kind.primitive * 2), number.address());
                }
                call(0x8017794c, normal, to);
                write<u16>(to + 6, 0);
                write<u32>(to + 8, shape + 4 + corner * 12);
                write<u32>(to + 12, shape + kind.primitive + 4 + corner * 12);
                to += 16;
            }
            shape += kind.size();
        }
        write<u32>(model[4 + i], count * each);
    }
    return to;
}

u32 unpackModel(Ptr<u16> data, u32 to, Ptr<u32> model, s32 blended) { return build<150>(data, to, model, blended); }

// Divides by a little more.
u32 unpackModelBroken(Ptr<u16> data, u32 to, Ptr<u32> model, s32 blended) { return build<140>(data, to, model, blended); }

}  // namespace

PORT(0x80188e24, unpackModel, unpackModelBroken)
