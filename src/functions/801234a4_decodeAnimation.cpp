#include "ported.h"
#include "registry.h"

// 801234a4  int decodeAnimation(const u8* data, Frame* out)
//
// Unpacks a whole animation into an array of 100-byte frames and returns how many there are. The data starts with the first frame as it is; that
// one is copied to out[0] and to the previous frame of decodeFrame (801236a8h). The others follow, packed, and are decoded one after the other
// until decodeFrame says it was the last by setting the word at 8019128ch, which this clears before starting.
// The marker of the first frame is not looked at, so there are always two frames at least.
// The number of the frame being decoded is kept in the word at 80191288h, which ends up holding the count.
// out has to be even; neither pointer has to be a multiple of four.
//
// Side effects: out, the previous frame, those two words.

using namespace game;

namespace {

const Ptr<u32> c_index{0x80191288}, c_marker{0x8019128c};

// Sixteen bytes at a time, each block read before it is written, and four at the end.
void copyFrame(u32 to, u32 from) {
    for (u32 at = 0; at < Frame::c_size; at += 16) {
        const u32 size = at < 96 ? 16 : 4;
        u8 block[16];
        for (u32 i = 0; i < size; i++) block[i] = read<u8>(from + at + i);
        for (u32 i = 0; i < size; i++) write<u8>(to + at + i, block[i]);
    }
}

template <bool seeds>
s32 decodeAll(Ptr<u8> data, Ptr<Frame> out) {
    if (seeds) copyFrame(0x801adbc0, data.address());
    copyFrame(out.address(), data.address());
    s32 offset = Frame::c_size;
    *c_index = 1;
    *c_marker = 0;
    do {
        offset = decodeFrame(data, out + s32(*c_index), offset);
        *c_index += 1;
    } while (*c_marker == 0);
    return *c_index;
}

}  // namespace

s32 game::decodeAnimation(Ptr<u8> data, Ptr<Frame> out) { return decodeAll<true>(data, out); }

namespace {

// Starts from whatever the previous animation left.
s32 decodeAnimationBroken(Ptr<u8> data, Ptr<Frame> out) { return decodeAll<false>(data, out); }

}  // namespace

PORT(0x801234a4, decodeAnimation, decodeAnimationBroken)
