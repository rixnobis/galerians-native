#include "mesh.h"
#include "registry.h"

// 80187bf8  void turnMatrixAround(s32 angle, u8 axis)
//
// Turns the matrix on top of the stack (801eb560h) around one axis, 'x', 'y' or 'z'. The matrix for work (801eb56ch) becomes the one that changes nothing (801872f0h) in any case, and nothing else happens with another letter. Otherwise the library turns that one, by RotMatrixX (801780e0h), RotMatrixY (80178280h) or RotMatrixZ (80178420h),
// the nine numbers of the top one are loaded into the GTE as its rotation, and multiplyBySet (8018bd88h) writes the product over the top one. Its place stays.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <u32 aroundZ>
void turn(s32 angle, u8 axis) {
    const Ref<u32> top(0x801eb560), work(0x801eb56c);
    call(0x801872f0, u32(work));
    u32 around;
    switch (axis) {
        case 'x': around = 0x801780e0; break;
        case 'y': around = 0x80178280; break;
        case 'z': around = aroundZ; break;
        default: return;
    }
    call(around, angle, u32(work));
    mesh::loadNine(0, top);
    call(0x8018bd88, u32(work), u32(top));
}

void turnMatrixAround(s32 angle, u8 axis) { turn<0x80178420>(angle, axis); }

// Takes z for y.
void turnMatrixAroundBroken(s32 angle, u8 axis) { turn<0x80178280>(angle, axis); }

}  // namespace

PORT(0x80187bf8, turnMatrixAround, turnMatrixAroundBroken)
