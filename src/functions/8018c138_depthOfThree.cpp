#include "mesh.h"
#include "registry.h"

// 8018c138  u32 depthOfThree(u32 a, u32 b, u32 c)
//
// What entry of the ordering table three depths make: AVSZ3 (158002dh), of 16 bits of each.
//
// Side effects: those, and what is left in the GTE.

using namespace game;

namespace {

template <u32 first>
u32 depth(u32 a, u32 b, u32 c) {
    gte::setData(first, a);
    gte::setData(18, b);
    gte::setData(19, c);
    gte::command(mesh::c_depthOfThree);
    return gte::data(7);
}

u32 depthOfThree(u32 a, u32 b, u32 c) { return depth<17>(a, b, c); }

// The first where it doesn't count.
u32 depthOfThreeBroken(u32 a, u32 b, u32 c) { return depth<16>(a, b, c); }

}  // namespace

PORT(0x8018c138, depthOfThree, depthOfThreeBroken)
