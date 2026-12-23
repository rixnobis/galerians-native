#include "ported.h"
#include "registry.h"

// 801885c8  void lookFrom(s32 x, s32 y, s32 z, s32 toX, s32 toY, s32 toZ, s32 roll)
//
// Puts the camera somewhere and has it look at something. Its three angles go to the halfwords at the address in the word at 801eb540h. The second is ratan2 (80178820h) of x less toX and toZ less z. The first is ratan2 of toY less y and how far it is on the ground, SquareRoot0 (80177830h) of the sum of the two squares. The third is minus the last argument, in tenths of a degree, and half a turn, 1800: that times 4096, divided by 3600 toward zero.
// The matrix whose address is in the word at 801eb574h, the camera's, begins as the one that changes nothing (801872f0h), and is turned by the library, RotMatrixY (80178280h) by the second angle, RotMatrixX (801780e0h) by the first and RotMatrixZ (80178420h) by the third, each read back as a signed halfword. Then the three words at +20 of the matrix for work at the address in the word at 801e2588h become -x, -y and -z,
// and CompMatrixLV (80177c80h) multiplies the camera's with that one, and then the one of the lens (801eb564h, see setLens, 8018842ch) with the result, which goes to the camera's both times. What the work matrix has for its nine numbers is taken as it is.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <s32 upright>
void look(s32 x, s32 y, s32 z, s32 toX, s32 toY, s32 toZ, s32 roll) {
    const Ptr<s16> angles{read<u32>(0x801eb540)};
    const u32 across = toX - x, along = toZ - z;
    angles[1] = call<s32>(0x80178820, x - toX, s32(along));
    const s32 distance = call<s32>(0x80177830, across * across + along * along);
    angles[0] = call<s32>(0x80178820, toY - y, distance);
    angles[2] = s32(-(u32(roll + upright) << 12)) / 3600;
    const u32 camera = read<u32>(0x801eb574);
    call(0x801872f0, camera);
    call(0x80178280, s16(angles[1]), camera);
    call(0x801780e0, s16(angles[0]), camera);
    call(0x80178420, s16(angles[2]), camera);
    const Ptr<u32> work{read<u32>(0x801e2588)};
    work[5] = -x;
    work[6] = -y;
    work[7] = -z;
    call(0x80177c80, camera, work, camera);
    call(0x80177c80, read<u32>(0x801eb564), camera, camera);
}

void lookFrom(s32 x, s32 y, s32 z, s32 toX, s32 toY, s32 toZ, s32 roll) { look<1800>(x, y, z, toX, toY, toZ, roll); }

// With its head down.
void lookFromBroken(s32 x, s32 y, s32 z, s32 toX, s32 toY, s32 toZ, s32 roll) { look<0>(x, y, z, toX, toY, toZ, roll); }

}  // namespace

PORT(0x801885c8, lookFrom, lookFromBroken)
