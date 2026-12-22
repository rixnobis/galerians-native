#include "ported.h"
#include "registry.h"

// 8013445c  s32 placeMovie(s16 x, s16 y)
//
// Puts the movie at a place in video memory: x and y of the first of its two places and of the slice, and of the second place the same x and 240 lines further down. The slice is 24 wide, which is 16 pixels in 24 bits.
// Returns 1.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 lines>
s32 place(s16 x, s16 y) {
    const Ptr<u16> places = movie().places(), slice = movie().slice();
    places[0] = x;
    places[1] = y;
    places[4] = x;
    places[5] = y + lines;
    slice[0] = x;
    slice[1] = y;
    slice[2] = 24;
    return 1;
}

}  // namespace

s32 game::placeMovie(s16 x, s16 y) { return place<240>(x, y); }

namespace {

// Has the second one 256 lines down.
s32 placeMovieBroken(s16 x, s16 y) { return place<256>(x, y); }

}  // namespace

PORT(0x8013445c, placeMovie, placeMovieBroken)
