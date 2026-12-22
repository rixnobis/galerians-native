#include "ported.h"
#include "registry.h"

// 801341d4  void finishMovieFrame()
//
// Waits until the frame of the movie being decoded is done, which an interrupt says in the word at +52, and makes that word 0 for the next one. If it was 0 to begin with and still is after being looked at 800000h times, the text "time out in decoding !" is printed, the frame counts as
// done, and the place of the next one is prepared, by the look of it like the interrupt would have done it: the other one of the two, and the slice at its left end.
// Here the port has to let the guest run, or the interrupt never comes. Between two looks it calls 80165ee4h, a function of the game that does nothing. A look takes less of the guest's time then than one of the original's, so the port gives up earlier.
// The movie's address is read again every time.
//
// Side effects: those, and the print. Returns nothing.

using namespace game;

namespace {

template <u32 turn>
void finish() {
    for (u32 looks = 0x800000; !movie().decoded();) {
        if (--looks) {
            call(0x80165ee4);
            continue;
        }
        library::print(0x8011a79c);
        const Movie late = movie();
        late.decoded() = 1;
        const u32 place = late.place() ^ turn;
        late.place() = place;
        late.slice()[0] = late.places()[place * 4];
        late.slice()[1] = late.places()[place * 4 + 1];
    }
    movie().decoded() = 0;
}

}  // namespace

void game::finishMovieFrame() { finish<1>(); }

namespace {

// Stays at the same place.
void finishMovieFrameBroken() { finish<0>(); }

}  // namespace

PORT(0x801341d4, finishMovieFrame, finishMovieFrameBroken)
