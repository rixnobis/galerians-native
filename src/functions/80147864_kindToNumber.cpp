#include "ported.h"
#include "registry.h"

// 80147864  s32 kindToNumber(s16 kind)
//
// Turns a kind of actor, 0 to 38, into a number from 16 to 20, or 7 for kind 35. The one caller sets actors up, so it could be which set of sounds or animations they use.
//   17   0, 1, 6, 19, 23, 25, 28, 36, 37, 38       18   2, 7, 26, 27
//   19   8, 14, 22, 24, 34                         20   9
//   16   every other kind, and what isn't one
//
// Side effects: none.

using namespace game;

namespace {

template <s32 only>
s32 numberFor(s16 kind) {
    switch (kind) {
        case 35:
            return 7;
        case 0: case 1: case 6: case 19: case 23: case 25: case 28: case 36: case 37: case 38:
            return 17;
        case 2: case 7: case 26: case 27:
            return 18;
        case 8: case 14: case 22: case 24: case 34:
            return 19;
        case 9:
            return only;
        default:
            return 16;
    }
}

}  // namespace

s32 game::kindToNumber(s16 kind) { return numberFor<20>(kind); }

namespace {

// Gives kind 9 what 8 has.
s32 kindToNumberBroken(s16 kind) { return numberFor<19>(kind); }

}  // namespace

PORT(0x80147864, kindToNumber, kindToNumberBroken)
