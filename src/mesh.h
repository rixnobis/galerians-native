// What the functions that go through a whole list of points or shapes in the GTE have in common.
#pragma once

#include "gte.h"
#include "ported.h"

namespace mesh {

using namespace guest;

constexpr u32 c_projectThree = 0x280030, c_projectOne = 0x180001, c_facing = 0x1400006, c_depthOfThree = 0x158002d, c_depthOfFour = 0x168002e, c_lightThree = 0x118043f;

// Two words for one of the GTE's three vectors: x and y, and z.
inline void loadPoint(u32 vector, u32 from) {
    gte::setData(vector * 2, read<u32>(from));
    gte::setData(vector * 2 + 1, read<u32>(from + 4));
}

// Puts a primitive in front of the others in an entry of the ordering table. The top byte of its first word is how long it is.
inline void link(u32 primitive, u32 entry, u32 length) {
    const u32 before = read<u32>(entry);
    write<u32>(entry, primitive & 0x00ffffff);
    write<u32>(primitive, before | length);
}

// Nine numbers of 16 bits, in the five words of a matrix of the GTE: 0 for the rotation, 8 for where the lights come from.
inline void loadNine(u32 first, u32 matrix) {
    for (u32 i = 0; i < 5; i++) gte::setControl(first + i, read<u32>(matrix + i * 4));
}

inline void loadPlace(u32 matrix) {
    for (u32 i = 0; i < 3; i++) gte::setControl(5 + i, read<u32>(matrix + 20 + i * 4));
}

// Multiplies two matrices, places and all; the result can be the first one. The columns of the second go through the first in IR1 to IR3, and its place as vector 0, with 16 bits of each number.
inline void compose(u32 first, u32 second, u32 out) {
    loadNine(0, first);
    for (u32 column = 0; column < 3; column++) {
        for (u32 row = 0; row < 3; row++) gte::setData(9 + row, read<u16>(second + column * 2 + row * 6));
        gte::command(0x49e012);
        for (u32 row = 0; row < 3; row++) write<u16>(out + column * 2 + row * 6, gte::data(9 + row));
    }
    loadPlace(first);
    gte::setData(0, read<u16>(second + 20) | read<u16>(second + 24) << 16);
    gte::setData(1, read<u32>(second + 28));
    gte::command(0x480012);
    for (u32 i = 0; i < 3; i++) write<u32>(out + 20 + i * 4, gte::data(25 + i));
}

}  // namespace mesh
