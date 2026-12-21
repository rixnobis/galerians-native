#include "registry.h"

// 8012decc  void pickNearestRotation(const Rotation* from, Rotation* to)
//
// Rotation is three 16-bit angles, x y z at +0 +2 +4, 4096 to a turn. The same orientation can be written two ways:
// (x, y, z) and (x + half a turn, half a turn - y, z + half a turn). This rewrites `to` in the second way when that one is
// nearer to `from`, so that interpolating between the two goes the short way.
// Nearer is judged on x and z only: the sum of the two absolute differences, each difference first brought to -2048..2047. The
// second form has to be strictly nearer. y takes no part in the choice.
//
// Side effects: writes the three halfwords of `to` when it switches, nothing otherwise. The halfword at +6 is left
// alone. Returns nothing.

using namespace guest;

namespace {

struct Rotation : View {
    static constexpr u32 c_size = 8;
    FIELD(u16, x, 0)
    FIELD(u16, y, 2)
    FIELD(u16, z, 4)
};

constexpr s32 c_halfTurn = 2048;

// Shortest way from b to a, as a size.
s32 distance(s32 a, s32 b) {
    const s32 difference = a - b;
    const s32 wrapped = (difference & 0xfff) - ((difference & 0x800) << 1);
    return wrapped < 0 ? -wrapped : wrapped;
}

template <bool negateY>
void pick(Ptr<Rotation> from, Ptr<Rotation> to) {
    const s32 fromX = (*from).x(), fromZ = (*from).z();
    const s32 x = (*to).x(), y = (*to).y(), z = (*to).z();
    const s32 otherX = x + c_halfTurn;
    const s32 otherY = negateY ? c_halfTurn - y : c_halfTurn + y;
    const s32 otherZ = z + c_halfTurn;
    if (distance(fromX, otherX) + distance(fromZ, otherZ) < distance(fromX, x) + distance(fromZ, z)) {
        (*to).x() = otherX;
        (*to).y() = otherY;
        (*to).z() = otherZ;
    }
}

void pickNearestRotation(Ptr<Rotation> from, Ptr<Rotation> to) { pick<true>(from, to); }

// Adds half a turn to y like to the other two.
void pickNearestRotationBroken(Ptr<Rotation> from, Ptr<Rotation> to) { pick<false>(from, to); }

}  // namespace

PORT(0x8012decc, pickNearestRotation, pickNearestRotationBroken)
