#include "registry.h"

// 801236a8  int decodeFrame(const u8* data, Frame* out, int offset)
//
// Decodes one frame of an animation from data+offset into out, and returns the offset of the byte after it.
// A Frame is 100 bytes: 16 triples of 16-bit values, then four bytes copied as they come. Each of the 48 values is
// stored in one or two bytes, told apart by bit 0 of the first:
//   set    two bytes, absolute: the first one shifted right by one with its sign is the high byte, the second is the low byte
//   clear  one byte, relative: the byte shifted right by one with its sign is subtracted from the same value of the previous frame
// The previous frame is a single one for the whole game, at 801adbc0h. All 100 bytes of the new frame are copied over it at the
// end, so frames have to be decoded in order.
// When bit 15 of the halfword at +98 is set, 1 is stored to the word at 8019128ch. It is never cleared here.
//
// Side effects: out, the previous frame, and that word. out has to be even; the copy copes with it not being a multiple of four.

using namespace guest;

namespace {

constexpr u32 c_values = 48;

struct Frame : View {
    static constexpr u32 c_size = 100;
    FIELD_ARRAY(u16, values, 0)
    FIELD_ARRAY(u8, tail, 96)
    FIELD(u16, flags, 98)
    FIELD_ARRAY(u8, bytes, 0)
};

const Ptr<Frame> c_previous{0x801adbc0};
const Ptr<u32> c_marker{0x8019128c};

template <s32 sign>
s32 decode(Ptr<u8> data, Ptr<Frame> out, s32 offset) {
    Ptr<u8> p = data + offset;
    const Frame frame = *out, previous = *c_previous;
    for (u32 i = 0; i < c_values; i++) {
        const u8 first = *p++;
        const s32 value = s8(first) >> 1;
        if (first & 1) {
            const u8 low = *p++;
            frame.values()[i] = u16((value << 8) | low);
        } else {
            frame.values()[i] = u16(previous.values()[i] + sign * value);
        }
    }
    for (u32 i = 0; i < 4; i++) frame.tail()[i] = u8(*p++);
    for (u32 i = 0; i < Frame::c_size; i++) previous.bytes()[i] = u8(frame.bytes()[i]);
    if (frame.flags() & 0x8000) *c_marker = 1;
    return s32(p.address() - data.address());
}

s32 decodeFrame(Ptr<u8> data, Ptr<Frame> out, s32 offset) { return decode<-1>(data, out, offset); }

// Adds the differences.
s32 decodeFrameBroken(Ptr<u8> data, Ptr<Frame> out, s32 offset) { return decode<1>(data, out, offset); }

}  // namespace

PORT(0x801236a8, decodeFrame, decodeFrameBroken)
