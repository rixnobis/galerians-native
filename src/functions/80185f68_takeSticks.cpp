#include "ported.h"
#include "registry.h"

// 80185f68  void takeSticks(const u8* data, Pad* pad)
//
// What a pad with sticks sent, its two bytes of buttons and four for the sticks. With the buttons it does the same as takeButtons (80185e14h), written out here again.
// Then the third to sixth byte go to where the words at +20, +24, +28 and +32 of the pad say. The last two are of the left stick, and become buttons as well, in the halfword whose address is at +44: above 192 across is 2000h, right, below 64 8000h, left, above 192 down 4000h, down, and below 64 1000h, up. What that was before is kept in the halfword at +60. The halfword whose address is at +48 has those that weren't held before,
// and the one at +52 those that are new or repeat, by the same rule as with the buttons, with the delay at +16 and the period at +17, but with the counters at +57 and +58, and any of them repeats.
// If bit 0 of the byte at +59 is set, all three are added to those of the buttons.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

struct Pad : View {
    FIELD(u16, before, 12)
    FIELD(u16, repeating, 14)
    FIELD(u8, delay, 16)
    FIELD(u8, period, 17)
    FIELD(u8, sticksToo, 59)
    FIELD(u16, stickBefore, 60)
    // The addresses of three halfwords: held, pressed, and pressed or repeated.
    Ref<u16> button(u32 i) const { return Ref<u16>(read<u32>(base + i * 4)); }
    Ref<u16> stick(u32 i) const { return Ref<u16>(read<u32>(base + 44 + i * 4)); }
    Ref<u8> position(u32 i) const { return Ref<u8>(read<u32>(base + 20 + i * 4)); }
};

// Whether what is held counts as pressed again. counters: two bytes, how long it has been held, and since when it repeats.
u16 repeat(const Pad& pad, u16 held, bool canRepeat, u32 counters) {
    Ref<u8> waited(counters), since(counters + 1);
    if (!canRepeat) {
        since = 0;
        waited = 0;
        return 0;
    }
    const bool now = !waited || waited == pad.delay();
    if (waited <= pad.delay()) {
        waited += 1;
        return now ? held : 0;
    }
    const u8 before = since;
    since = before + 1;
    if (before <= pad.period()) return 0;
    since = 0;
    return held;
}

template <u8 low>
void take(Ptr<u8> data, u32 at) {
    const Pad pad{at};
    pad.before() = u16(pad.button(0));
    pad.button(0) = ~(data[0] << 8 | data[1]);
    pad.button(1) = pad.button(0) & (pad.button(0) ^ pad.before());
    pad.button(2) = repeat(pad, pad.button(0), pad.repeating() & pad.button(0), at + 18);

    pad.stickBefore() = u16(pad.stick(0));
    pad.stick(0) = 0;
    for (u32 i = 0; i < 4; i++) pad.position(i) = u8(data[2 + i]);
    if (pad.position(2) > 192) {
        pad.stick(0) |= 0x2000;
    } else if (pad.position(2) < low) {
        pad.stick(0) |= 0x8000;
    }
    if (pad.position(3) > 192) {
        pad.stick(0) |= 0x4000;
    } else if (pad.position(3) < low) {
        pad.stick(0) |= 0x1000;
    }
    pad.stick(1) = pad.stick(0) & (pad.stick(0) ^ pad.stickBefore());
    pad.stick(2) = repeat(pad, pad.stick(0), pad.stick(0), at + 57);
    if (!(pad.sticksToo() & 1)) return;
    for (u32 i = 0; i < 3; i++) pad.button(i) |= pad.stick(i);
}

void takeSticks(Ptr<u8> data, u32 pad) { take<64>(data, pad); }
void takeSticksBroken(Ptr<u8> data, u32 pad) { take<60>(data, pad); }

}  // namespace

PORT(0x80185f68, takeSticks, takeSticksBroken)
