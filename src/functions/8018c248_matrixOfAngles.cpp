#include "ported.h"
#include "registry.h"

// 8018c248  Matrix* matrixOfAngles(const s16* angles, Matrix* out)
//
// The nine numbers of the matrix that turns by three angles, in 4096ths, around x, y and z. Sines and cosines are in a table of 4096 words at 80196c70h, the sine in the low half, by the angle's low 12 bits; for one below 0 it takes the opposite angle and turns the sine around. With s and c for them, and every product shifted right by 12 before it is used further:
// cz cy, -(sz cy), sy; sz cx - (cz -sy) sx, cz cx + (sz -sy) sx, -(cy sx); sz sx + (cz -sy) cx, cz sx - (sz -sy) cx, cy cx.
// In the two with a minus in front of a product it is turned around before the shift. Returns the matrix.
//
// Side effects: those nine.

using namespace game;

namespace {

struct Turn {
    s32 sine, cosine;
};

template <u32 mask>
Turn lookUp(s32 angle) {
    const s32 word = read<s32>(0x80196c70 + (u32(angle < 0 ? -angle : angle) & mask) * 4);
    return {angle < 0 ? -s32(s16(word)) : s16(word), word >> 16};
}

template <u32 mask>
u32 turn(Ptr<s16> angles, u32 out) {
    const Turn x = lookUp<mask>(angles[0]), y = lookUp<mask>(angles[1]), z = lookUp<mask>(angles[2]);
    const auto times = [](s32 a, s32 b) { return a * b >> 12; };
    const s32 back = -y.sine, zc = times(z.cosine, back), zs = times(z.sine, back);
    const Ptr<u16> m{out};
    m[2] = y.sine;
    m[5] = -(y.cosine * x.sine) >> 12;
    m[8] = times(y.cosine, x.cosine);
    m[0] = times(z.cosine, y.cosine);
    m[1] = -(z.sine * y.cosine) >> 12;
    m[3] = times(z.sine, x.cosine) - times(zc, x.sine);
    m[6] = times(z.sine, x.sine) + times(zc, x.cosine);
    m[4] = times(z.cosine, x.cosine) + times(zs, x.sine);
    m[7] = times(z.cosine, x.sine) - times(zs, x.cosine);
    return out;
}

u32 matrixOfAngles(Ptr<s16> angles, u32 out) { return turn<0xfff>(angles, out); }

// Only half the way around.
u32 matrixOfAnglesBroken(Ptr<s16> angles, u32 out) { return turn<0x7ff>(angles, out); }

}  // namespace

PORT(0x8018c248, matrixOfAngles, matrixOfAnglesBroken)
