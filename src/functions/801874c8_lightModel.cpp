#include "mesh.h"
#include "registry.h"

// 801874c8  void lightModel(const Model* model)
//
// Lights the shapes of a model, one colour for each normal. The matrix whose address is in the word at 801eb55ch, where the lights come from, is multiplied with the one on top of the stack (801eb560h) into the one for work (801eb56ch), by the GTE and multiplyBySet (8018bd88h), and the nine numbers of the result go into the GTE's matrix for the lights, control registers 8 to 12.
// A model has eight addresses. The second four are of lists of normals, for the four kinds of shapes in the first four (see drawModel, 8018b52ch). A list begins with their number in a word, and each has 16 bytes: the normal in two words, and the addresses of two words for the colour, one in the primitive for each buffer.
// The colour of the thing itself is in the word whose address is at 801e2590h. For every normal its top byte is overwritten with the one that is in the first word for the colour, since that is the kind of the primitive. Then NCCS (108041bh), and the colour goes into the first of the two words, and from there into the second.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <u32 lists>
void light(Ptr<u32> model) {
    mesh::loadNine(0, read<u32>(0x801eb55c));
    call(0x8018bd88, read<u32>(0x801eb560), read<u32>(0x801eb56c));
    mesh::loadNine(8, read<u32>(0x801eb56c));
    for (u32 kind = 0; kind < lists; kind++) {
        const u32 list = model[4 + kind], colour = read<u32>(0x801e2590), count = read<u32>(list);
        for (u32 i = 0; i < count; i++) {
            const u32 normal = list + 4 + i * 16, first = read<u32>(normal + 8);
            write<u8>(colour + 3, read<u8>(first + 3));
            mesh::loadPoint(0, normal);
            gte::setData(6, read<u32>(colour));
            gte::command(0x108041b);
            write<u32>(first, gte::data(22));
            write<u32>(read<u32>(normal + 12), read<u32>(first));
        }
    }
}

void lightModel(Ptr<u32> model) { light<4>(model); }

// Without the last kind.
void lightModelBroken(Ptr<u32> model) { light<3>(model); }

}  // namespace

PORT(0x801874c8, lightModel, lightModelBroken)
