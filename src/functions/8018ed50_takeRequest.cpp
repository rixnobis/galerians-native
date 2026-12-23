#include "drive.h"
#include "registry.h"

// 8018ed50  void takeRequest()
//
// Has a look at what is asked for with the sound from the disc, the word at 801eb6d8h (see drive.h), when no command is under way. With 0 nothing. Otherwise the word at 801acb78h, how long the state stays, becomes 1.
// With 1 the four words of it become those of what is being done at 801eb6c8h, and the request 0.
// With 2, to play, it goes by the state. 0 or 1, nothing plays: the same, and then beginPlaying (8018f590h). 2, something does: CdReadyCallback(0) (801731d8h), the state becomes 3, and the words at 801acb68h and 801acb80h 1 and 5; the request stays, for when that has ended. With any other state it only stays.
// With 3, to stop: 0 or 1, nothing plays, and 3, it is stopping already, only the request becomes 0. With 2 the same is done as before, and then the four words of the request are taken over, whose first is 3 as well, and the request becomes 0. With any other state it stays.
// Any other request stays.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 idle>
void take() {
    Ref<u32> asked(drive::c_asked);
    const Ref<u32> state(drive::c_done);
    if (!asked) return;
    write<u32>(0x801acb78, 1);
    const auto takeOver = [&] {
        drive::copyFour(drive::c_asked, drive::c_done);
        asked = 0;
    };
    if (asked == 1) {
        takeOver();
    } else if (asked == 2) {
        if (state == 2) {
            drive::beginStopping();
        } else if (state < idle) {
            takeOver();
            call(0x8018f590);
        }
    } else if (asked == 3) {
        if (state == 2) {
            drive::beginStopping();
            takeOver();
        } else if (state < 2 || state == 3) {
            asked = 0;
        }
    }
}

void takeRequest() { take<2>(); }

// Not when something has played before.
void takeRequestBroken() { take<1>(); }

}  // namespace

PORT(0x8018ed50, takeRequest, takeRequestBroken)
