#include "ported.h"
#include "registry.h"

// 8012a028  s32 stepText(unused, unused, unused, u32 leftover)
//
// Goes on with a text on the screen, in the structure at 801afec0h that wrapLine (8012a18ch) describes, up to the next thing that takes time. The halfword at +10h says which item is next, and the items are the 8 bytes each at the address at +28h. By the kind of the item:
//   0  the end: returns 0, and the item stays the next one
//   1  a new line: the halfword at +4 goes down by 15, and on with the next item
//   2  a new page: the number of the item after it goes to +24h, and on with that one
//   3  sets bits 1 and 2 of the halfword at +18h and returns -1
//   4  the halfword at +2 of the item goes to the one at 801aff50h; sets bits 1 and 3 and returns -1. How long to wait, I think
//   5  a question: makeYesNo (8012a76ch) for the box at 801afef0h, -1 to the halfword at +1ah, which is the answer, sets bits 1 and 4 and returns -1
//   others  a character: returns the kind, which is signed
// After all but 0 the number at +10h has gone up by one.
// The last argument of makeYesNo is whatever is in $a3, which is this function's own, the fourth. The two before it are zero there.
//
// 80129b74  s16 answerGiven()
//
// Returns the signed halfword at +1ah of that structure, 801afedah.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 lineHeight>
s32 step(u32 leftover) {
    const Layout layout = c_layout;
    const Ref<u16> next(layout.base + 0x10), flags(layout.base + 0x18), top(layout.base + 4);
    const auto wait = [&](u16 bits) {
        write<u16>(flags.address(), flags | bits);
        write<u16>(next.address(), next + 1);
        return -1;
    };
    for (;;) {
        const u32 item = read<u32>(layout.base + 0x28) + next * 8;
        const s16 kind = read<s16>(item);
        switch (kind) {
            case 0:
                return 0;
            case 1:
                write<u16>(top.address(), top - lineHeight);
                write<u16>(next.address(), next + 1);
                break;
            case 2:
                write<u16>(next.address(), next + 1);
                write<u16>(layout.base + 0x24, next);
                break;
            case 3:
                return wait(6);
            case 4: {
                const u16 frames = read<u16>(item + 2);
                wait(0xa);
                write<u16>(0x801aff50, frames);
                return -1;
            }
            case 5:
                makeYesNo(0x801afef0, 0, 0, leftover);
                write<u16>(layout.base + 0x1a, 0xffff);
                return wait(0x12);
            default:
                write<u16>(next.address(), next + 1);
                return kind;
        }
    }
}

}  // namespace

s32 game::stepText(u32, u32, u32, u32 leftover) { return step<15>(leftover); }

namespace {

// Has lines of 16.
s32 stepTextBroken(u32, u32, u32, u32 leftover) { return step<16>(leftover); }

s16 answerGiven() { return lastAnswer(); }

// Reads the halfword before it.
s16 answerGivenBroken() { return read<s16>(0x801afed8); }

}  // namespace

PORT(0x80129b74, answerGiven, answerGivenBroken)
PORT(0x8012a028, stepText, stepTextBroken)
