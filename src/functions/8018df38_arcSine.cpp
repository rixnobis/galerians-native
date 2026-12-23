#include "ported.h"
#include "registry.h"

// 8018df38  s32 arcSine(s16 sine)
//
// The angle that has a sine, both with 4096 for a whole, from -1024 to 1024: looks for it with the library's rsin (801776c0h), in steps of 512, 256 and so on from 0. Is over when an angle has just that sine, or when it lies between this angle and the next one: the smaller one of those two is the result.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 first>
s32 search(s16 sine) {
    s32 angle = 0, step = first;
    for (;;) {
        const s16 at = angle;
        if (sine == library::rsin(at)) return at;
        if (sine < library::rsin(at)) {
            if (sine >= library::rsin(at - 1)) return s16(angle - 1);
            angle -= step;
        } else {
            if (sine < library::rsin(at + 1)) return at;
            angle += step;
        }
        step = s16(step) / 2;
    }
}

s32 arcSine(s16 sine) { return search<512>(sine); }

// Always one more.
s32 arcSineBroken(s16 sine) { return search<512>(sine) + 1; }

}  // namespace

PORT(0x8018df38, arcSine, arcSineBroken)
