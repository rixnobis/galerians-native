#include "ported.h"
#include "registry.h"

// 801340c8  void unpackFrame()
//
// Waits for the next frame of the movie, asking nextMovieFrame (8013414ch) up to 800000h times, and unpacks it, with the library's DecDCTvlc, into the other one of the two buffers for that, whose addresses are at +18h of the movie; the word at +28h says which. Then the library may
// have the memory of the frame back (StFreeRing). Without a frame it does nothing.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 turn>
void unpackTo() {
    u32 frame;
    u32 tries = 0x800000;
    while (!(frame = nextMovieFrame())) {
        if (--tries == 0) return;
    }
    const Movie playing = movie();
    const u32 which = playing.code() ^ turn;
    playing.code() = which;
    library::movieDecode(frame, playing.codes()[which]);
    library::movieFree(frame);
}

}  // namespace

void game::unpackFrame() { unpackTo<1>(); }

namespace {

// Uses the same buffer again.
void unpackFrameBroken() { unpackTo<0>(); }

}  // namespace

PORT(0x801340c8, unpackFrame, unpackFrameBroken)
