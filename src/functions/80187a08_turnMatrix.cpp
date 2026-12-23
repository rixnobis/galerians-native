#include "mesh.h"
#include "registry.h"

// 80187a08  void turnMatrix(const s16* angles)
//
// Turns the matrix on top of the stack (801eb560h) by three angles. matrixOfAngles (8018c248h) makes a matrix of them in the one for work (801eb56ch), and the top one is multiplied with that and takes the result, in the GTE like moveMatrix (801877a4h) does it: nine numbers by columns in IR1 to IR3, and then the place at +20 of the one for work, whatever is there, as vector 0.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <bool back>
void turn(u32 angles) {
    const Ref<u32> top(0x801eb560), work(0x801eb56c);
    call(0x8018c248, angles, u32(work));
    if (back) {
        mesh::compose(work, top, top);
    } else {
        mesh::compose(top, work, top);
    }
}

void turnMatrix(u32 angles) { turn<false>(angles); }

// The other way round.
void turnMatrixBroken(u32 angles) { turn<true>(angles); }

}  // namespace

PORT(0x80187a08, turnMatrix, turnMatrixBroken)
