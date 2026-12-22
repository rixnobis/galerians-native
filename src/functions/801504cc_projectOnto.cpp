#include "ported.h"
#include "registry.h"

// 801504cc  void projectOnto(const Vector* axis, const Vector* v, Vector* out)
//
// Vectors are three 32-bit signed numbers. Computes d = v . axis, then stores d * axis >> 24, component by component: the projection of v on the
// axis when both have 12 fractional bits and the axis is of length one. An axis of zero gives zero.
// Everything wraps at 32 bits, so with 12 fractional bits v has to be of a length around one as well.
//
// Side effects: out. The components of the axis are read again between the stores. Returns nothing.

using namespace game;

namespace {

template <s32 shift>
void project(Ptr<s32> axis, Ptr<s32> v, Ptr<s32> out) {
    if ((axis[0] | axis[1] | axis[2]) == 0) {
        for (u32 i = 0; i < 3; i++) out[i] = 0;
        return;
    }
    const s32 along = v[0] * axis[0] + v[1] * axis[1] + v[2] * axis[2];
    for (u32 i = 0; i < 3; i++) out[i] = (along * axis[i]) >> shift;
}

}  // namespace

void game::projectOnto(Ptr<s32> axis, Ptr<s32> v, Ptr<s32> out) { project<24>(axis, v, out); }

namespace {

// Shifts by half of that.
void projectOntoBroken(Ptr<s32> axis, Ptr<s32> v, Ptr<s32> out) { project<12>(axis, v, out); }

}  // namespace

PORT(0x801504cc, projectOnto, projectOntoBroken)
