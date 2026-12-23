#include "mesh.h"
#include "registry.h"

// 8018c088  void fadeThree(const u32* a, const u32* b, const u32* c, s32 part, u32* outA, u32* outB, u32* outC)
//
// DPCT (f8002ah): three colours towards the far colour by the fourth argument, in 4096ths. All three results have the top byte of the third colour.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <bool own>
void fade(Ptr<u32> a, Ptr<u32> b, Ptr<u32> c, s32 part, Ptr<u32> outA, Ptr<u32> outB, Ptr<u32> outC) {
    gte::setData(20, a[0]);
    gte::setData(21, b[0]);
    gte::setData(22, c[0]);
    gte::setData(6, own ? c[0] : a[0]);
    gte::setData(8, part);
    gte::command(0xf8002a);
    outA[0] = gte::data(20);
    outB[0] = gte::data(21);
    outC[0] = gte::data(22);
}

void fadeThree(Ptr<u32> a, Ptr<u32> b, Ptr<u32> c, s32 part, Ptr<u32> outA, Ptr<u32> outB, Ptr<u32> outC) { fade<true>(a, b, c, part, outA, outB, outC); }

// With the top byte of the first.
void fadeThreeBroken(Ptr<u32> a, Ptr<u32> b, Ptr<u32> c, s32 part, Ptr<u32> outA, Ptr<u32> outB, Ptr<u32> outC) { fade<false>(a, b, c, part, outA, outB, outC); }

}  // namespace

PORT(0x8018c088, fadeThree, fadeThreeBroken)
