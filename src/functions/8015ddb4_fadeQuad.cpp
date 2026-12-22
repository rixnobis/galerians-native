#include "ported.h"
#include "registry.h"

// 8015ddb4  void fadeQuad(Quad* quad, s16 step)
//
// Changes a level by step and paints a four-cornered primitive in that shade of grey. The level is the halfword at 801cb3c4h. Going up it stops
// at 255 and going down at 0; each limit is only tested in its own direction, on the 16-bit sum taken as signed.
// The low byte of the level goes to the three colour bytes of each corner, which are 8 bytes apart starting at quad+4: the layout of a
// Gouraud quad.
//
// Side effects: the level and those 12 bytes. Returns nothing.

using namespace game;

namespace {

const Ptr<s16> c_level{0x801cb3c4};

template <bool bothLimits>
void fade(Ptr<u8> quad, s16 step) {
    s16 level = s16(c_level[0] + step);
    if ((bothLimits || step >= 0) && level >= 256) level = 255;
    if ((bothLimits || step < 0) && level < 0) level = 0;
    c_level[0] = level;
    for (u32 corner = 0; corner < 4; corner++) {
        for (u32 channel = 0; channel < 3; channel++) quad[4 + corner * 8 + channel] = u8(level);
    }
}

}  // namespace

void game::fadeQuad(Ptr<u8> quad, s16 step) { fade<false>(quad, step); }

namespace {

// Tests both limits both ways.
void fadeQuadBroken(Ptr<u8> quad, s16 step) { fade<true>(quad, step); }

}  // namespace

PORT(0x8015ddb4, fadeQuad, fadeQuadBroken)
