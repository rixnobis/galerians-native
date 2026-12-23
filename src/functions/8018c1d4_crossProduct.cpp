#include "mesh.h"
#include "registry.h"

// 8018c1d4  void crossProduct(const s32* a, const s32* b, s32* out)
//
// The cross product of two vectors of three words each, of which only the low 16 bits count, by the GTE's OP (170000ch, without a shift). The first one goes to the control registers 0, 2 and 4, whose low halves are the diagonal of the rotation, and those get back what they had. The result is from MAC1 to MAC3.
//
// Side effects: that, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <bool keeps>
void cross(Ptr<u32> a, Ptr<u32> b, Ptr<u32> out) {
    const u32 before[] = {gte::control(0), gte::control(2), gte::control(4)};
    for (u32 i = 0; i < 3; i++) gte::setControl(i * 2, a[i]);
    for (u32 i = 0; i < 3; i++) gte::setData(9 + i, b[i]);
    gte::command(0x170000c);
    for (u32 i = 0; i < 3; i++) out[i] = gte::data(25 + i);
    for (u32 i = 0; i < 3 && keeps; i++) gte::setControl(i * 2, before[i]);
}

void crossProduct(Ptr<u32> a, Ptr<u32> b, Ptr<u32> out) { cross<true>(a, b, out); }

// Doesn't put the rotation back.
void crossProductBroken(Ptr<u32> a, Ptr<u32> b, Ptr<u32> out) { cross<false>(a, b, out); }

}  // namespace

PORT(0x8018c1d4, crossProduct, crossProductBroken)
