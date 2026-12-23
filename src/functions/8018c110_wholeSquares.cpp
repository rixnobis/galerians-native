#include "mesh.h"
#include "registry.h"

// 8018c110  s32* wholeSquares(const s32* numbers, s32* out)
//
// The squares of three numbers, of which 16 bits count: SQR a00428h. Returns the second argument.
//
// Side effects: those, and what is left in the GTE.

using namespace game;

namespace {

void loadIR(Ptr<u32> from) {
    for (u32 i = 0; i < 3; i++) gte::setData(9 + i, from[i]);
}

template <u32 command>
u32 square(Ptr<u32> from, Ptr<u32> out) {
    loadIR(from);
    gte::command(command);
    for (u32 i = 0; i < 3; i++) out[i] = gte::data(25 + i);
    return out.address();
}

u32 wholeSquares(Ptr<u32> numbers, Ptr<u32> out) { return square<0xa00428>(numbers, out); }

// In 4096ths.
u32 wholeSquaresBroken(Ptr<u32> numbers, Ptr<u32> out) { return square<0xa80428>(numbers, out); }

}  // namespace

PORT(0x8018c110, wholeSquares, wholeSquaresBroken)
