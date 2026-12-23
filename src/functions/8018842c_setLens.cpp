#include "ported.h"
#include "registry.h"

// 8018842c  void setLens(s32 wide, s32 size)
//
// How the camera sees. The first argument is how wide the view is, in tenths of a degree, and is kept between 20 and 1790. Half of that as an angle of which 4096 are a full turn, 2048 times it divided by 3600, goes through the library's rcos (80177790h) and rsin (801776c0h). How far away the screen is, by 8018c028h, control register 26 of the GTE, is the cosine times the height of the screen, the word at 80193e34h, 240, divided by twice the sine.
// The second argument is in tenths. The word at 801e2578h becomes that times 4096 divided by 10, times the width, the word at 80193e30h, 320, divided by 320, times 240 divided by the height, each step a signed 32-bit number, and rounded toward zero.
// The matrix whose address is in the word at 801eb564h becomes the one that changes nothing (801872f0h), and scaleColumns (8018be78h) then multiplies its columns with the three words from 801e2578h on, of which this sets only the first.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 widest>
void set(s32 wide, s32 size) {
    const Ref<s32> width(0x80193e30), height(0x80193e34);
    Ref<s32> across(0x801e2578);
    const s32 half = (wide < 20 ? 20 : wide > widest ? widest : wide) * 2048 / 3600;
    const s32 cosine = call<s32>(0x80177790, half);
    const s32 sine = call<s32>(0x801776c0, half);
    call(0x8018c028, divide(cosine * height, sine * 2));
    const s32 scaled = s32(u32(size) << 12) / 10;
    across = scaled;
    across = s32(u32(s32(width)) * scaled) / 320;
    across = divide(u32(s32(across)) * 240, height);
    const Ref<u32> matrix(0x801eb564);
    call(0x801872f0, u32(matrix));
    call(0x8018be78, u32(matrix), across.address());
}

void setLens(s32 wide, s32 size) { set<1790>(wide, size); }
void setLensBroken(s32 wide, s32 size) { set<1000>(wide, size); }

}  // namespace

PORT(0x8018842c, setLens, setLensBroken)
