#include "mesh.h"
#include "registry.h"

// 8018c158  u32 depthOfFour(u32 a, u32 b, u32 c, u32 d)
//
// What entry of the ordering table four depths make: AVSZ4 (168002eh), of 16 bits of each.
//
// Side effects: those, and what is left in the GTE.

using namespace game;

namespace {

template <u32 command>
u32 depth(u32 a, u32 b, u32 c, u32 d) {
    gte::setData(16, a);
    gte::setData(17, b);
    gte::setData(18, c);
    gte::setData(19, d);
    gte::command(command);
    return gte::data(7);
}

u32 depthOfFour(u32 a, u32 b, u32 c, u32 d) { return depth<mesh::c_depthOfFour>(a, b, c, d); }

// Without the first.
u32 depthOfFourBroken(u32 a, u32 b, u32 c, u32 d) { return depth<mesh::c_depthOfThree>(a, b, c, d); }

}  // namespace

PORT(0x8018c158, depthOfFour, depthOfFourBroken)
