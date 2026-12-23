#include "mesh.h"
#include "registry.h"

// 8018c17c  void crossProductSmall(const s32* a, const s32* b, s32* out)
//
// Like crossProduct (8018c1d4h), the vector at right angles to two others, but in 4096ths: OP 178000ch. The first goes to control registers 0, 2 and 4 of the GTE, whole words, of which it uses the low halves, and what was in them is put back afterwards. The second goes to IR1 to IR3. The result is what is in MAC1 to MAC3.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

void loadIR(Ptr<u32> from) {
    for (u32 i = 0; i < 3; i++) gte::setData(9 + i, from[i]);
}

template <u32 command>
void cross(Ptr<u32> a, Ptr<u32> b, Ptr<u32> out) {
    const u32 kept[] = {gte::control(0), gte::control(2), gte::control(4)};
    for (u32 i = 0; i < 3; i++) gte::setControl(i * 2, a[i]);
    loadIR(b);
    gte::command(command);
    for (u32 i = 0; i < 3; i++) out[i] = gte::data(25 + i);
    for (u32 i = 0; i < 3; i++) gte::setControl(i * 2, kept[i]);
}

void crossProductSmall(Ptr<u32> a, Ptr<u32> b, Ptr<u32> out) { cross<0x178000c>(a, b, out); }

// Whole.
void crossProductSmallBroken(Ptr<u32> a, Ptr<u32> b, Ptr<u32> out) { cross<0x170000c>(a, b, out); }

}  // namespace

PORT(0x8018c17c, crossProductSmall, crossProductSmallBroken)
