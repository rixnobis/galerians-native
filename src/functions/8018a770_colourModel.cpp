#include "ported.h"
#include "registry.h"

// 8018a770  void colourModel(const u32* model, u32 colour)
//
// Gives all squares and triangles of a model a colour, the word at +4 of both primitives. The top byte of it is the one that is in the first primitive of each list.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 buffers>
void give(Ptr<u32> model, u32 colour) {
    for (u32 kind = 0; kind < 2; kind++) {
        const u32 list = model[kind], size = kind ? 88 : 112, primitive = kind ? 32 : 40;
        const u32 whole = (colour & 0x00ffffff) | read<u8>(list + 4 + 7) << 24;
        const u16 count = read<u16>(list);
        for (u32 i = 0; i < count; i++) {
            for (u32 buffer = 0; buffer < buffers; buffer++) write<u32>(list + 4 + i * size + buffer * primitive + 4, whole);
        }
    }
}

void colourModel(Ptr<u32> model, u32 colour) { give<2>(model, colour); }

// Only for the first buffer.
void colourModelBroken(Ptr<u32> model, u32 colour) { give<1>(model, colour); }

}  // namespace

PORT(0x8018a770, colourModel, colourModelBroken)
