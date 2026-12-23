#include "ported.h"
#include "registry.h"

// 8018a31c  u32 copyPlainModel(const u32* model, u32* out, u32 to)
//
// Copies a model without shaded shapes, see unpackModel (80188e24h): the lists of squares and triangles, 112 and 88 bytes for each, with the word with their number and 11h or 10h in front, one behind the other. The two shaded lists are empty, only the words 130000h and 120000h.
// Of the lists of normals the first two addresses are taken over, at +16 and +20, so the normals of the copy are the same as before, and the colours go to the old model. The other two addresses aren't set. Returns the end.
//
// Side effects: those.

using namespace game;

namespace {

struct Kind {
    u32 size, mark;
};
constexpr Kind c_kinds[] = {{112, 0x110000}, {88, 0x100000}};

template <u32 less>
u32 copy(Ptr<u32> model, Ptr<u32> out, u32 to) {
    for (u32 i = 0; i < 2; i++) {
        const u32 list = model[i];
        const u16 count = read<u16>(list);
        out[i] = to;
        write<u32>(to, count | c_kinds[i].mark);
        out[4 + i] = u32(model[4 + i]);
        const u32 bytes = count * c_kinds[i].size;
        for (u32 k = 4; k < bytes + 4 - less; k += 4) write<u32>(to + k, read<u32>(list + k));
        to += 4 + bytes;
    }
    out[2] = to;
    write<u32>(to, 0x130000);
    out[3] = to + 4;
    write<u32>(to + 4, 0x120000);
    return to + 8;
}

u32 copyPlainModel(Ptr<u32> model, Ptr<u32> out, u32 to) { return copy<0>(model, out, to); }

// Without the last word of each list.
u32 copyPlainModelBroken(Ptr<u32> model, Ptr<u32> out, u32 to) { return copy<4>(model, out, to); }

}  // namespace

PORT(0x8018a31c, copyPlainModel, copyPlainModelBroken)
