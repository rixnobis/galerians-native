#include "mesh.h"
#include "registry.h"

// 8018c0c4  void fadeNumbers(const s32* from, s32 part, u32* out)
//
// INTPL (980011h): three numbers towards the far colour by the second argument, in 4096ths, and a 16th of them as a colour goes to the third. Its top byte is that of what is in the GTE's register for a colour.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

void loadIR(Ptr<u32> from) {
    for (u32 i = 0; i < 3; i++) gte::setData(9 + i, from[i]);
}

template <s32 less>
void fade(Ptr<u32> from, s32 part, Ptr<u32> out) {
    loadIR(from);
    gte::setData(8, part - less);
    gte::command(0x980011);
    out[0] = gte::data(22);
}

void fadeNumbers(Ptr<u32> from, s32 part, Ptr<u32> out) { fade<0>(from, part, out); }
void fadeNumbersBroken(Ptr<u32> from, s32 part, Ptr<u32> out) { fade<100>(from, part, out); }

}  // namespace

PORT(0x8018c0c4, fadeNumbers, fadeNumbersBroken)
