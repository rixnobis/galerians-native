#include "ported.h"
#include "registry.h"

// 80189fb0  u32 shadeModel(const u32* model, u32* out, u32 to)
//
// Makes a model with a colour for each corner out of one with a colour for each shape. A model has the addresses of four lists, squares, triangles, and both again shaded, see unpackModel (80188e24h). The first two of the new one are empty, only the words 110000h and 100000h.
// The third has a shaded square for each square of the old model, and the fourth a shaded triangle for each triangle: the corners, and for both buffers the places in the texture, the colours of the texture and the page, the halfwords at +14 and +22 of the old one, all from its first primitive. All colours are 128. Whatever the old one has in its third and fourth list is left out, and so are the normals. Returns the end.
// The code is 3ch and the length 12, which is right for a square. The original writes the same two into the triangles, where it would have to be 34h and 9.
//
// Side effects: those.

using namespace game;

namespace {

struct Kind {
    u32 corners, primitive, shaded, mark;
};
constexpr Kind c_kinds[] = {{4, 40, 52, 0x130000}, {3, 32, 40, 0x120000}};

template <bool right>
u32 shade(Ptr<u32> model, Ptr<u32> out, u32 to) {
    out[0] = to;
    write<u32>(to, 0x110000);
    out[1] = to + 4;
    write<u32>(to + 4, 0x100000);
    to += 8;
    for (u32 i = 0; i < 2; i++) {
        const Kind& kind = c_kinds[i];
        const u16 count = read<u16>(model[i]);
        out[2 + i] = to;
        write<u32>(to, count | kind.mark);
        to += 4;
        u32 from = model[i] + 4;
        const bool isTriangle = kind.corners == 3;
        for (u32 n = 0; n < count; n++) {
            const Ptr<u16> old{from + kind.primitive * 2}, corners{to + kind.shaded * 2};
            for (u32 k = 0; k < kind.corners * 4; k++) {
                if (k % 4 < 3) corners[k] = u16(old[k]);
            }
            for (u32 buffer = 0; buffer < 2; buffer++) {
                const u32 primitive = to + buffer * kind.shaded;
                write<u8>(primitive + 3, right && isTriangle ? 9 : 12);
                write<u8>(primitive + 7, right && isTriangle ? 0x34 : 0x3c);
                write<u16>(primitive + 26, read<u16>(from + 22));
                write<u16>(primitive + 14, read<u16>(from + 14));
                for (u32 k = 0; k < kind.corners; k++) {
                    for (u32 b = 0; b < 2; b++) write<u8>(primitive + 12 + k * 12 + b, read<u8>(from + 12 + k * 8 + b));
                    for (u32 b = 0; b < 3; b++) write<u8>(primitive + 4 + k * 12 + b, 128);
                }
            }
            from += kind.primitive * 2 + kind.corners * 8;
            to += kind.shaded * 2 + kind.corners * 8;
        }
    }
    return to;
}

u32 shadeModel(Ptr<u32> model, Ptr<u32> out, u32 to) { return shade<false>(model, out, to); }

// Triangles as they should be.
u32 shadeModelBroken(Ptr<u32> model, Ptr<u32> out, u32 to) { return shade<true>(model, out, to); }

}  // namespace

PORT(0x80189fb0, shadeModel, shadeModelBroken)
