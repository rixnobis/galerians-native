#include "mesh.h"
#include "registry.h"

// 8018c060  void fadeLit(const s32* light, const u32* colour, s32 part, u32* out)
//
// DPCL (680029h): a colour, times three numbers for how much light there is, and then towards the far colour by the third argument, in 4096ths. The last one gets the result, with the top byte of the colour.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

void loadIR(Ptr<u32> from) {
    for (u32 i = 0; i < 3; i++) gte::setData(9 + i, from[i]);
}

template <u32 less>
void fade(Ptr<u32> light, Ptr<u32> colour, s32 part, Ptr<u32> out) {
    loadIR(light);
    gte::setData(6, colour[0]);
    gte::setData(8, part - less);
    gte::command(0x680029);
    out[0] = gte::data(22);
}

void fadeLit(Ptr<u32> light, Ptr<u32> colour, s32 part, Ptr<u32> out) { fade<0>(light, colour, part, out); }
void fadeLitBroken(Ptr<u32> light, Ptr<u32> colour, s32 part, Ptr<u32> out) { fade<100>(light, colour, part, out); }

}  // namespace

PORT(0x8018c060, fadeLit, fadeLitBroken)
