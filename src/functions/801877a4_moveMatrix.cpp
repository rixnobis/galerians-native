#include "mesh.h"
#include "registry.h"

// 801877a4  void moveMatrix(s32 x, s32 y, s32 z)
//
// Moves the matrix on top of the stack, whose address is in the word at 801eb560h, by a way in its own directions. The three numbers go to the words at +20, +24 and +28 of the matrix at the address in the word at 801e2588h, one for work, and then the top one is multiplied with that and takes the result.
// In the GTE: the nine numbers of the top one are the rotation, and the columns of the other one go through it one after the other by way of IR1 to IR3 (MVMVA 49e012h). Then the old place is the translation, and the way goes through as vector 0 with it (480012h), of whose x and y only 16 bits count and of z as well.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <u32 columns>
void move(s32 x, s32 y, s32 z) {
    const Ref<u32> work(0x801e2588), top(0x801eb560);
    write<u32>(work + 20, x);
    write<u32>(work + 24, y);
    write<u32>(work + 28, z);
    for (u32 i = 0; i < 5; i++) gte::setControl(i, read<u32>(top + i * 4));
    for (u32 column = 0; column < columns; column++) {
        for (u32 row = 0; row < 3; row++) gte::setData(9 + row, read<u16>(work + column * 2 + row * 6));
        gte::command(0x49e012);
        for (u32 row = 0; row < 3; row++) write<u16>(top + column * 2 + row * 6, gte::data(9 + row));
    }
    for (u32 i = 5; i < 8; i++) gte::setControl(i, read<u32>(top + i * 4));
    gte::setData(0, read<u16>(work + 20) | read<u16>(work + 24) << 16);
    gte::setData(1, read<u32>(work + 28));
    gte::command(0x480012);
    for (u32 i = 0; i < 3; i++) write<u32>(top + 20 + i * 4, gte::data(25 + i));
}

void moveMatrix(s32 x, s32 y, s32 z) { move<3>(x, y, z); }

// Leaves the last column as it is.
void moveMatrixBroken(s32 x, s32 y, s32 z) { move<2>(x, y, z); }

}  // namespace

PORT(0x801877a4, moveMatrix, moveMatrixBroken)
