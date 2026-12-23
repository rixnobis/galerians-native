#include "ported.h"
#include "registry.h"

// 80187984  void scaleMatrix(s32 x, s32 y, s32 z)
//
// Makes the matrix on top of the stack (801eb560h) larger or smaller in its own three directions, by percents. Each number, times 4096 in 32 bits and divided by 100, toward zero, is one of the three scaleColumns (8018be78h) gets, on the stack.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <s32 whole>
void scale(s32 x, s32 y, s32 z) {
    const Stack by(12);
    const s32 percents[] = {x, y, z};
    for (u32 i = 0; i < 3; i++) write<u32>(by.address() + i * 4, s32(u32(percents[i]) << 12) / whole);
    call(0x8018be78, read<u32>(0x801eb560), by.address());
}

void scaleMatrix(s32 x, s32 y, s32 z) { scale<100>(x, y, z); }
void scaleMatrixBroken(s32 x, s32 y, s32 z) { scale<101>(x, y, z); }

}  // namespace

PORT(0x80187984, scaleMatrix, scaleMatrixBroken)
