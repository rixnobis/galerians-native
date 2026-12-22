#include "ported.h"
#include "registry.h"

// 80130dc0  void pan(s16 position, s16 volume, s16* left, s16* right)
//
// Splits a volume in two for a position from 0 to 128, 64 being the middle:
//   left   the volume up to 64, then volume * 2 - volume * position / 64, so down to nothing at 128
//   right  volume * position / 64 under 64, the volume from there on
// The division rounds toward zero. Both are cut to 16 bits, and then a negative one becomes 0 and one that is over the volume the volume. A negative volume gives
// zeros in the middle.
// That the first one is the left is an assumption.
//
// Side effects: the two halfwords. Returns nothing.

using namespace game;

namespace {

s16 clamp(s32 value, s16 volume) {
    const s16 cut = value;
    if (cut < 0) return 0;
    return cut < volume ? cut : volume;
}

template <s32 middle>
Stereo split(s16 position, s16 volume) {
    return {clamp(position <= middle ? volume : volume * -position / 64 + volume * 2, volume),
            clamp(position >= middle ? volume : volume * position / 64, volume)};
}

void store(Stereo sides, Ptr<s16> left, Ptr<s16> right) {
    *left = sides.left;
    *right = sides.right;
}

}  // namespace

Stereo game::panned(s16 position, s16 volume) { return split<64>(position, volume); }

namespace {

void pan(s16 position, s16 volume, Ptr<s16> left, Ptr<s16> right) { store(panned(position, volume), left, right); }

// Has the middle lower than it is.
void panBroken(s16 position, s16 volume, Ptr<s16> left, Ptr<s16> right) { store(split<48>(position, volume), left, right); }

}  // namespace

PORT(0x80130dc0, pan, panBroken)
