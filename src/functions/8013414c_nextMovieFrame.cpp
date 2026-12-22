#include "ported.h"
#include "registry.h"

// 8013414c  u32 nextMovieFrame()
//
// Waits for the next frame of the movie to have come in from the disc: asks the library's StGetNext up to 800000h times. If that isn't enough it returns 0.
// With a frame, the header the library gives tells about it: the halfword at +18, its height, goes to the slice of the movie, the one at +16, its width, to the word at 801929d0h, and when its number, at +8, is that of the last frame of the movie, or above, the
// word at 801929d8h becomes 1. Returns the address of the frame's data.
// StGetNext gets the addresses of two words on the stack.
//
// Side effects: those, and what the library does.

using namespace game;

namespace {

template <u32 early>
u32 next() {
    const Stack stack(8);
    const Ptr<u32> results{stack.address()};
    u32 tries = 0x800000;
    while (library::streamNext(stack.address(), stack.address() + 4)) {
        if (--tries == 0) return 0;
    }
    const u32 header = results[1];
    movie().slice()[3] = read<u16>(header + 18);
    write<u32>(0x801929d0, read<u16>(header + 16));
    if (read<u32>(header + 8) + early >= movie().frames()) write<u32>(0x801929d8, 1);
    return results[0];
}

}  // namespace

u32 game::nextMovieFrame() { return next<0>(); }

namespace {

// Stops a frame early.
u32 nextMovieFrameBroken() { return next<1>(); }

}  // namespace

PORT(0x8013414c, nextMovieFrame, nextMovieFrameBroken)
