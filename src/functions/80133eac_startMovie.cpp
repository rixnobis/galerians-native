#include "ported.h"
#include "registry.h"

// 80133eac  s32 startMovie(s32 frames)
//
// Starts a movie, whose place on the disc is at +38h of the movie, and unpacks its first frame. The number of its frames goes to +6ch. The decoder is reset (DecDCTReset(0)) and gets takeSlice (801342b0h) for what to call when a slice is done (DecDCToutCallback); the library's 80173010h gets the memory at the address in the word at 801c0014h and 32, the size of the ring in sectors, 64 kB.
// Behind that ring, at +10000h, +38000h, +60000h and +62d00h, are the two buffers for unpacked frames and the two for slices. The two places and the slice get the size, by the words at 801929d0h and 801929d4h: the height for all, and 1.5 times the width, rounded toward zero, for the places, since the picture has 24 bits.
// Then 801765b0h, 801769c0h (0, 1, 0fffffffh and a leftover), 80176780h (1, 1, 7fffffffh, 0, 0), and the drive, each asked until it takes it: CdlSetloc, CdlSetmode with 128, CdlDemute, and CdRead2 with mode 1c0h. At last unpackFrame (801340c8h). Returns 1.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 ring>
s32 start(s32 frames) {
    const Movie movie = game::movie();
    movie.frames() = frames;
    call(0x8017e1d0, 0);
    call(0x8017e460, 0x801342b0u);
    const u32 memory = read<u32>(0x801c0014);
    call(0x80173010, memory, ring);
    call(0x801765b0);
    movie.codes()[0] = memory + 0x10000;
    movie.codes()[1] = memory + 0x38000;
    movie.pictures()[0] = memory + 0x60000;
    movie.pictures()[1] = memory + 0x62d00;
    const u16 width = read<s32>(0x801929d0) * 3 / 2, height = read<u16>(0x801929d4);
    movie.places()[2] = width;
    movie.places()[6] = width;
    movie.places()[3] = height;
    movie.places()[7] = height;
    movie.slice()[3] = height;
    call(0x801769c0, 0, 1, 0x0fffffff, movie.base);
    call(0x80176780, 1, 1, 0x7fffffff, 0, 0);
    const Stack stack(4);
    write<u8>(stack.address(), 128);
    while (!library::cdControl(2, movie.base + 0x38, 0)) {}
    while (!library::cdControl(14, stack.address(), 0)) {}
    while (!library::cdControl(12, 0, 0)) {}
    while (!call<s32>(0x80176250, read<u8>(stack.address()) | 0x140)) {}
    unpackFrame();
    return 1;
}

}  // namespace

s32 game::startMovie(s32 frames) { return start<32>(frames); }

namespace {

s32 startMovieBroken(s32 frames) { return start<16>(frames); }

}  // namespace

PORT(0x80133eac, startMovie, startMovieBroken)
