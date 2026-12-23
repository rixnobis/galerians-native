#include "mesh.h"
#include "registry.h"

// 8018a484  void fogModel(const u32* model, u32 colour)
//
// Colours the squares and triangles of a model by how far away they are, from a colour towards the far colour of the GTE. For each its first corner goes through the GTE by RTPS (180001h), with the matrix that is set, which leaves in IR0 how much, and DPCS (780010h) makes the colour, that goes into the first word for the colour of both primitives. The top byte is that of the first square, or the first triangle, whatever is there when there is none.
// The scratchpad gets all of it on the way, at the addresses in these words: 801eb548h the corner, two words, 801eb550h the colour, 801eb54ch the depth divided by 4, 801e2594h where it is on the screen, 801e2598h IR0, and 801e259ch first the flags and then the result, from where it is read.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <u32 depth>
void fog(Ptr<u32> model, u32 colour) {
    const Ref<u32> corner(0x801eb548), given(0x801eb550), distance(0x801eb54c), screen(0x801e2594), part(0x801e2598), result(0x801e259c);
    write<u32>(given, colour);
    for (u32 kind = 0; kind < 2; kind++) {
        const u32 list = model[kind], size = kind ? 88 : 112, primitive = kind ? 32 : 40;
        write<u8>(given + 3, read<u8>(list + 4 + 7));
        const u16 count = read<u16>(list);
        for (u32 i = 0; i < count; i++) {
            const u32 shape = list + 4 + i * size;
            for (u32 k = 0; k < 8; k += 4) write<u32>(corner + k, read<u32>(shape + primitive * 2 + k));
            mesh::loadPoint(0, corner);
            gte::command(mesh::c_projectOne);
            write<u32>(screen, gte::data(14));
            write<u32>(part, gte::data(8));
            write<u32>(result, gte::control(31));
            write<u32>(distance, s32(gte::data(19)) >> depth);
            gte::setData(6, read<u32>(given));
            gte::setData(8, read<u32>(part));
            gte::command(0x780010);
            write<u32>(result, gte::data(22));
            for (u32 buffer = 0; buffer < 2; buffer++) write<u32>(shape + 4 + buffer * primitive, read<u32>(result));
        }
    }
}

void fogModel(Ptr<u32> model, u32 colour) { fog<2>(model, colour); }
void fogModelBroken(Ptr<u32> model, u32 colour) { fog<3>(model, colour); }

}  // namespace

PORT(0x8018a484, fogModel, fogModelBroken)
