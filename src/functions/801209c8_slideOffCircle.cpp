#include "ported.h"
#include "registry.h"

// 801209c8  s32 slideOffCircle(int fromX, int fromY, int* x, int* y, const Shape* shape)
//
// One of the ways around a circle, by its radius: slideAroundCircle (80120a28h) when that is below the word at 80191264h, else 80120bd8h, with the same five arguments. No session has called the second, and it stays in the guest.
//
// Side effects: those of the two. Returns what they return.

using namespace game;

namespace {

template <s32 more>
s32 choose(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) {
    const s32 radius = (*shape).data()[2];
    if (radius < read<s32>(0x80191264) + more) return slideAroundCircle(fromX, fromY, x, y, shape);
    return call<s32>(0x80120bd8, fromX, fromY, x, y, shape);
}

}  // namespace

s32 game::slideOffCircle(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) { return choose<0>(fromX, fromY, x, y, shape); }

namespace {

// Has the limit itself on the wrong side.
s32 slideOffCircleBroken(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape) { return choose<1>(fromX, fromY, x, y, shape); }

}  // namespace

PORT(0x801209c8, slideOffCircle, slideOffCircleBroken)
