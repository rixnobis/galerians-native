#include "registry.h"

// 80147640  int skipToChange(History* history)
//
// History is a ring of 32 halfwords, then the current position, a halfword at +40h, and a number of entries, a halfword at +42h.
// Starting after the position, looks at up to that many entries for the end of a run: skips the ones with bits 6 and 7 both clear, then the ones with the
// same value in those two bits as the first that has any, and stops at the first that differs, which may have both clear.
// When it finds one, moves the position to the entry before it and returns 1. Otherwise returns 0 and changes nothing. The number of entries
// is not updated.
// When the entry it stops at is number 0 of the ring, the one before is stored as -1 (ffffh) and not as 31, so the next call would start from
// outside the ring.
//
// Side effects: the position.

using namespace guest;

namespace {

struct History : View {
    static constexpr u32 c_size = 0x44;
    FIELD_ARRAY(u16, entries, 0)
    FIELD(u16, position, 0x40)
    FIELD(u16, count, 0x42)
};

template <bool wraps>
s32 skip(Ptr<History> pointer) {
    const History history = *pointer;
    s32 at = history.position() == 31 ? 0 : history.position() + 1;
    const s32 count = history.count();
    u32 run = 0;
    for (s32 i = 0; i < count; i++) {
        const u32 bits = history.entries()[at] & 0xc0;
        if (run == 0) {
            run = bits;
        } else if (bits != run) {
            history.position() = wraps ? (at + 31) % 32 : at - 1;
            return 1;
        }
        if (++at >= 32) at = 0;
    }
    return 0;
}

s32 skipToChange(Ptr<History> history) { return skip<false>(history); }

// Gets the entry before number 0 right.
s32 skipToChangeBroken(Ptr<History> history) { return skip<true>(history); }

}  // namespace

PORT(0x80147640, skipToChange, skipToChangeBroken)
