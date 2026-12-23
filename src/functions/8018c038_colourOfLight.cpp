#include "mesh.h"
#include "registry.h"

// 8018c038  void colourOfLight(const s32* light, s32* out)
//
// What colour something gets by how much of each light falls on it: three words go to IR1 to IR3, of which 16 bits count, through the matrix of the colours, with the light from everywhere added (MVMVA 4da412h), and come back as words.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

void loadIR(Ptr<u32> from) {
    for (u32 i = 0; i < 3; i++) gte::setData(9 + i, from[i]);
}

template <u32 command>
void light(Ptr<u32> from, Ptr<u32> out) {
    loadIR(from);
    gte::command(command);
    for (u32 i = 0; i < 3; i++) out[i] = gte::data(9 + i);
}

void colourOfLight(Ptr<u32> from, Ptr<u32> out) { light<0x4da412>(from, out); }

// Without the light from everywhere.
void colourOfLightBroken(Ptr<u32> from, Ptr<u32> out) { light<0x4de412>(from, out); }

}  // namespace

PORT(0x8018c038, colourOfLight, colourOfLightBroken)
