#include "ported.h"
#include "registry.h"

// 8012a804  s16 askYesNo(YesNo* box, s16 x, s16 y)
//
// One frame of a question with two answers: answerYesNo (8012a9cch), and then drawYesNo (8012a864h) at the place given. Returns what the first returned.
//
// Side effects: those.

using namespace game;

namespace {

template <bool readsFirst>
s16 ask(u32 box, s16 x, s16 y) {
    if (!readsFirst) drawYesNo(box, s32(x), s32(y));
    const s16 answer = answerYesNo(box);
    if (readsFirst) drawYesNo(box, s32(x), s32(y));
    return answer;
}

}  // namespace

s16 game::askYesNo(u32 box, s16 x, s16 y) { return ask<true>(box, x, y); }

namespace {

// Draws before it reads the buttons.
s16 askYesNoBroken(u32 box, s16 x, s16 y) { return ask<false>(box, x, y); }

}  // namespace

PORT(0x8012a804, askYesNo, askYesNoBroken)
