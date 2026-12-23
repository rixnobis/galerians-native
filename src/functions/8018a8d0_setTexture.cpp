#include "ported.h"
#include "registry.h"

// 8018a8d0  void setTexture(u32 part, u16 page, u16 colours)
//
// Gives all shapes of a part another texture page and other colours. The part begins with the addresses of four lists: a count in a halfword, and from +4 on the shapes, 112, 88, 136 and 104 bytes each. In each shape there are two primitives, one for each buffer, of 40, 32, 52 and 40 bytes, by which they are the library's POLY_FT4, POLY_FT3, POLY_GT4 and
// POLY_GT3. The colours go to the halfword at +14 of a primitive, and the page to the one at +22, or +26 in the last two.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

// The lists of a part and what is in them, one after the other: quadrilaterals, triangles, and both again with a colour for each corner. Every shape has its primitive twice, one for each buffer.
struct Kind {
    u32 size, primitive, page;
};
constexpr Kind c_kinds[] = {{112, 40, 22}, {88, 32, 22}, {136, 52, 26}, {104, 40, 26}};

template <u32 buffers>
void give(Ptr<u32> part, u16 page, u16 colours) {
    for (s32 kind = 0; kind < 4; kind++) {
        const u32 list = part[kind];
        const Kind& k = c_kinds[kind];
        const s32 count = read<u16>(list);
        for (s32 i = 0; i < count; i++) {
            for (u32 b = 0; b < buffers; b++) {
                const u32 primitive = list + 4 + i * k.size + b * k.primitive;
                write<u16>(primitive + k.page, page);
                write<u16>(primitive + 14, colours);
            }
        }
    }
}

void setTexture(Ptr<u32> part, u16 page, u16 colours) { give<2>(part, page, colours); }

// Only in one of the two buffers.
void setTextureBroken(Ptr<u32> part, u16 page, u16 colours) { give<1>(part, page, colours); }

}  // namespace

PORT(0x8018a8d0, setTexture, setTextureBroken)
