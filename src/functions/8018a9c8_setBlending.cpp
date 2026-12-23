#include "ported.h"
#include "registry.h"

// 8018a9c8  void setBlending(u32 part, s16 on, u32 how)
//
// Has all shapes of a part blend with what is behind them, or not: bit 1 of the byte at +7 of every primitive. The lists are those of setTexture (8018a8d0h). How they do goes to bits 5 and 6 of the texture page of the first primitive, and the second one gets the same page. More bits than those two would go into the page as well.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

// The lists of a part and what is in them, one after the other: quadrilaterals, triangles, and both again with a colour for each corner. Every shape has its primitive twice, one for each buffer.
struct Kind {
    u32 size, primitive, page;
};
constexpr Kind c_kinds[] = {{112, 40, 22}, {88, 32, 22}, {136, 52, 26}, {104, 40, 26}};

template <u32 cleared>
void blend(Ptr<u32> part, s16 on, u32 how) {
    for (s32 kind = 0; kind < 4; kind++) {
        const u32 list = part[kind];
        const Kind& k = c_kinds[kind];
        const s32 count = read<u16>(list);
        for (s32 i = 0; i < count; i++) {
            const u32 first = list + 4 + i * k.size, second = first + k.primitive;
            for (const u32 code : {first + 7, second + 7}) write<u8>(code, on ? read<u8>(code) | 2 : read<u8>(code) & 0xfd);
            const u16 page = (read<u16>(first + k.page) & ~cleared) | how << 5;
            write<u16>(first + k.page, page);
            write<u16>(second + k.page, page);
        }
    }
}

void setBlending(Ptr<u32> part, s16 on, u32 how) { blend<0x60>(part, on, how); }

// Leaves a bit of what was there.
void setBlendingBroken(Ptr<u32> part, s16 on, u32 how) { blend<0x20>(part, on, how); }

}  // namespace

PORT(0x8018a9c8, setBlending, setBlendingBroken)
