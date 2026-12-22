#include "ported.h"
#include "registry.h"

// 80134028  void decodeFrame24()
//
// One step of playing a movie: gives what the frame before was unpacked to, one of the two addresses at +18h by the word at +28h of the movie, to the decoder with DecDCTin and 3, which means 24 bits, and has the first slice of the picture received, with DecDCTout, width * height / 2 words of it into one of the
// two buffers whose addresses are at +20h, by the word at +2ch. While the slices come in by themselves (takeSlice, 801342b0h) the next frame is unpacked (unpackFrame, 801340c8h), and then it waits for the end (finishMovieFrame, 801341d4h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 mode>
void decode() {
    library::movieSend(movie().codes()[movie().code()], mode);
    const Movie playing = movie();
    library::movieReceive(playing.pictures()[playing.picture()], s16(playing.slice()[2]) * s16(playing.slice()[3]) / 2);
    unpackFrame();
    finishMovieFrame();
}

}  // namespace

void game::decodeFrame24() { decode<3>(); }

namespace {

// In 16 bits.
void decodeFrame24Broken() { decode<2>(); }

}  // namespace

PORT(0x80134028, decodeFrame24, decodeFrame24Broken)
