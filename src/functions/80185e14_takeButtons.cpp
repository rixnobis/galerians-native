#include "ported.h"
#include "registry.h"

// 80185e14  void takeButtons(const u8* data, Pad* pad)
//
// What the buttons of a pad are now, from the two bytes it sent, the high one first, in which a 0 is a button that is held. A pad has 64 bytes here: three addresses of halfwords, for what is held, what has just been pressed, and what is pressed or repeats, at +12 what was held the time before, at +14 which buttons repeat, and then four bytes:
// how long it takes until they do, how long from one time to the next, and the two counters for that.
// Held is the opposite of the data, and just pressed what is held and wasn't. When none of the held ones is one that repeats, both counters and the third halfword become 0. Otherwise the third halfword has what is held the first time, the first counter being 0, and in the one it gets to the delay in; in the others 0. Behind the delay the second
// counter counts, and each time it was above the period before, the third halfword has what is held again, and the counter is 0. Until then the first one does.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

struct Pad : View {
    FIELD_PTR(u16, held, 0)
    FIELD_PTR(u16, pressed, 4)
    FIELD_PTR(u16, repeated, 8)
    FIELD(u16, before, 12)
    FIELD(u16, repeating, 14)
    FIELD(u8, delay, 16)
    FIELD(u8, period, 17)
    FIELD(u8, waited, 18)
    FIELD(u8, since, 19)
};

template <s32 late>
void readFrom(Ptr<u8> data, u32 at) {
    const Pad pad{at};
    pad.before() = *pad.held();
    *pad.held() = ~(data[0] << 8 | data[1]);
    *pad.pressed() = *pad.held() & (*pad.held() ^ pad.before());
    if (!(pad.repeating() & *pad.held())) {
        pad.since() = 0;
        pad.waited() = 0;
        *pad.repeated() = 0;
        return;
    }
    const bool now = !pad.waited() || pad.waited() == pad.delay();
    *pad.repeated() = now ? u16(*pad.held()) : 0;
    if (pad.waited() <= pad.delay()) {
        pad.waited() += 1;
        return;
    }
    const u8 since = pad.since();
    pad.since() = since + 1;
    if (since + late > pad.period()) {
        *pad.repeated() = *pad.held();
        pad.since() = 0;
    } else {
        *pad.repeated() = 0;
    }
}

void takeButtons(Ptr<u8> data, u32 pad) { readFrom<0>(data, pad); }

// Repeats a frame earlier.
void takeButtonsBroken(Ptr<u8> data, u32 pad) { readFrom<1>(data, pad); }

}  // namespace

PORT(0x80185e14, takeButtons, takeButtonsBroken)
