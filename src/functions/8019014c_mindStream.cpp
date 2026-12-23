#include "ported.h"
#include "registry.h"

// 8019014c  u32 mindStream(u32 stream)
//
// What a stream (openStream, 80190658h) needs in every frame. Without bit 0 of the word at +20, that it plays, nothing. Bit 2 of that is cleared, and set again when a volume isn't where it should be yet, and the halfword at +36 becomes the one at 801acb38h; its bit 0 is for a volume that has changed.
// The first volume goes from the word at +60 to the one at +52, by the one at +56 each time, up or down, but not past it. If its value isn't the signed halfword at +40 that becomes its low half, and bit 0 at +36 is set. If the one at +52 isn't what is at +40 then, bit 2 at +20 is set.
// The second one is the same in signed halfwords: from +46 to +42 by +44, with the one at +48 for its value.
//
// The rest is only for a stream whose list, at +8, has 1 in the first word. Bit 1 at +20 is cleared. When nothing happens with the sound from the disc any more (isAtWork, 8018f4cch) it is finishStream's (80190a80h). Otherwise, if bit 0 at +36 is set, setOwnVolume (8018f454h) gets the signed halfword at +40.
// Then, while it doesn't really play, 8018f4b8h returning 0, bit 1 at +20 is set, and if the word at +24 is above 0 it is one less, and when it gets to 0 8018f3c8h and finishStream are called. When it does play and whereItPlays (8018f434h) isn't 0, that less the second word of the piece, 12 bytes at the address at +12 of the list, by the signed halfword at +38, goes to the word at +28, how far it is.
// The halfword at +36 is 0 in the end. Returns 1, to go on with the next stream.
//
// 8018f4b8  bool isPlaying()
//
// Whether the word at 801acb80h is 4.
//
// Side effects: those.

using namespace game;

namespace {

struct Stream : View {
    FIELD_PTR(u32, list, 8)
    FIELD(u32, flags, 20)
    FIELD(s32, wait, 24)
    FIELD(u32, played, 28)
    FIELD(u16, changed, 36)
    FIELD(s16, piece, 38)
    FIELD(s16, volume, 40)
    FIELD(s16, secondGoal, 42)
    FIELD(s16, secondStep, 44)
    FIELD(s16, secondNow, 46)
    FIELD(s16, second, 48)
    FIELD(s32, goal, 52)
    FIELD(s32, step, 56)
    FIELD(s32, now, 60)
};

u32 isPlaying() { return read<u32>(0x801acb80) == 4; }
u32 isPlayingBroken() { return read<u32>(0x801acb80) == 3; }

// A step nearer, but not past it.
s32 approach(s32 now, s32 goal, s32 step) {
    if (now < goal) return now + step > goal ? goal : now + step;
    if (now > goal) return now - step < goal ? goal : now - step;
    return now;
}

template <s32 last>
u32 mind(u32 at) {
    const Stream stream{at};
    if (!(stream.flags() & 1)) return 1;
    stream.changed() = read<u16>(0x801acb38);
    stream.flags() &= ~4;
    stream.now() = approach(stream.now(), stream.goal(), stream.step());
    if (stream.now() != stream.volume()) {
        stream.volume() = stream.now();
        stream.changed() |= 1;
    }
    if (stream.goal() != stream.volume()) stream.flags() |= 4;
    stream.secondNow() = approach(stream.secondNow(), stream.secondGoal(), stream.secondStep());
    if (stream.secondNow() != stream.second()) {
        stream.second() = stream.secondNow();
        stream.changed() |= 1;
    }
    if (stream.secondGoal() != stream.second()) stream.flags() |= 4;
    if (stream.list()[0] == 1) {
        stream.flags() &= ~2;
        const u32 piece = stream.list()[3] + stream.piece() * 12;
        if (!call<u32>(0x8018f4cc)) {
            call(0x80190a80, at);
        } else {
            if (stream.changed() & 1) call(0x8018f454, s16(stream.volume()));
            if (!call<u32>(0x8018f4b8)) {
                stream.flags() |= 2;
                if (stream.wait() > 0) {
                    stream.wait() -= 1;
                    if (stream.wait() == last) {
                        call(0x8018f3c8);
                        call(0x80190a80, at);
                    }
                }
            } else if (call<u32>(0x8018f434)) {
                stream.played() = call<u32>(0x8018f434) - read<u32>(piece + 4);
            }
        }
    }
    stream.changed() = 0;
    return 1;
}

u32 mindStream(u32 stream) { return mind<0>(stream); }

// A frame too early.
u32 mindStreamBroken(u32 stream) { return mind<1>(stream); }

}  // namespace

PORT(0x8018f4b8, isPlaying, isPlayingBroken)
PORT(0x8019014c, mindStream, mindStreamBroken)
