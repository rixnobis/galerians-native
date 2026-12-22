#include "ported.h"
#include "registry.h"

// 801651dc  void mirrorPlayer(unused, Actor* image)
//
// What an actor does that is the player's image in a mirror, the one setMirror (8016508ch) was given.
// When the halfword at +6eh of the player is 1, a new animation, the image gets the same one with setAnimation (8012d2b4h), at the same speed, by the bits at +70h of the player: with bit 0 the pose goes over from the one before (bit 6 of the flags), with bit 2
// the number gets bit 14, and with bit 1 the image is a frame further afterwards. Both halfwords become zero.
// Bit 0 of the flags, the mirrored pose, is the opposite of the player's.
// Its place, x and z, is the player's, without the fraction of 12 bits, rounded toward zero, at the other side of the line (mirrorPoint, 801650e4h), and its heading is half a turn less the player's when the two z of the line are the same, plus a full turn when that would
// be zero or less, and a full turn less the player's otherwise: right only for a mirror along x or along z.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 half>
void mirror(u32 base) {
    const Actor player = *c_actors, image{base};
    Ref<u16> isNew{player.base + 0x6e}, marks{player.base + 0x70};
    if (isNew == 1) {
        if (marks & 1) image.flags() |= 0x40;
        write<u16>(base + 0x74, read<u16>(player.base + 0x74));
        giveAnimation(base, player.animation() | (marks & 4 ? 0x4000 : 0));
        if (marks & 2) write<u32>(base + 0x7c, read<u32>(base + 0x7c) + 100);
    }
    isNew = 0;
    marks = 0;
    image.flags() = (image.flags() & ~1u) | (~player.flags() & 1);

    const Ptr<s32> from = player.position(), to = image.position();
    mirrorPoint(from[0] / 4096, from[2] / 4096, to, to + 2);
    to[0] = to[0] << 12;
    to[2] = to[2] << 12;
    const s16 heading = player.heading();
    const bool alongX = read<u32>(0x801ccb18) == read<u32>(0x801ccb1c);
    image.heading() = alongX ? (heading < half ? half : half + 4096) - heading : 4096 - heading;
}

void mirrorPlayer(u32, u32 image) { mirror<2048>(image); }

// A quarter turn.
void mirrorPlayerBroken(u32, u32 image) { mirror<1024>(image); }

}  // namespace

PORT(0x801651dc, mirrorPlayer, mirrorPlayerBroken)
