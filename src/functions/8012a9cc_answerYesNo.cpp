#include "ported.h"
#include "registry.h"

// 8012a9cc  s32 answerYesNo(YesNo* box)
//
// Reads the buttons for a question with two answers, the halfword at 801ac8dch, by what isPressed (80165cech) says of four actions, in this order: 21 chooses the second answer, 20 the first, by the halfword at +56h being 0 or 1; 16 leaves the question; and 17 chooses the second answer.
// Returns -1 for the third and otherwise 0.
//
// Side effects: that halfword.

using namespace game;

namespace {

template <u32 leaves>
s32 answer(u32 box) {
    const auto pressed = [](u32 action) { return isPressed(action, read<u16>(0x801ac8dc)) & 0xffff; };
    if (pressed(21)) {
        write<u16>(box + 0x56, 0);
    } else if (pressed(20)) {
        write<u16>(box + 0x56, 1);
    } else if (pressed(leaves)) {
        return -1;
    } else if (pressed(17)) {
        write<u16>(box + 0x56, 0);
    }
    return 0;
}

}  // namespace

s32 game::answerYesNo(u32 box) { return answer<16>(box); }

namespace {

// Leaves with the other button.
s32 answerYesNoBroken(u32 box) { return answer<17>(box); }

}  // namespace

PORT(0x8012a9cc, answerYesNo, answerYesNoBroken)
