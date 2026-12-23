#include "ported.h"
#include "registry.h"

// 8018e008  s32 arcCosine(s16 cosine)
//
// The angle for a cosine, both with 4096 for a whole, by trying the library's rcos (80177790h). Begins with 1024, a right angle, and a step of 512. When it is exactly right, that is the result. When the cosine looked for is smaller, the angle has to be larger: if it isn't smaller than that of the next angle, that is the result, and otherwise it goes on a step further. When it is larger and smaller than that of the angle before, this one is the result, and otherwise it goes a step back.
// Each step is half the one before, down to 0, and with a number that isn't a cosine it never comes back.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 nearer>
s32 search(s16 cosine) {
    s32 angle = 1024;
    for (s32 step = 512;; step /= 2) {
        const s32 here = call<s32>(0x80177790, angle);
        if (here == cosine) return angle;
        if (cosine < here) {
            if (cosine >= call<s32>(0x80177790, angle + 1)) return angle + nearer;
            angle += step;
        } else {
            if (cosine < call<s32>(0x80177790, angle - 1)) return angle;
            angle -= step;
        }
    }
}

s32 arcCosine(s16 cosine) { return search<1>(cosine); }
s32 arcCosineBroken(s16 cosine) { return search<0>(cosine); }

}  // namespace

PORT(0x8018e008, arcCosine, arcCosineBroken)
