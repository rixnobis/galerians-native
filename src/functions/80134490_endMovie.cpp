#include "ported.h"
#include "registry.h"

// 80134490  s32 endMovie()
//
// Ends a movie: zeroes the word at 801929dch, by which the rest knows that one plays, sends the drive command 11, CdlMute, until it takes it, takes takeSlice away from the decoder (DecDCToutCallback(0)), stops the drive with command 9, CdlPause, likewise, calls 801765b0h and 80176610h, and clears a rectangle in video memory to black with ClearImage: the four halfwords at 8011a7b4h.
// Returns 1.
//
// Side effects: those. ClearImage gets a copy of the rectangle on the stack.

using namespace game;

namespace {

template <s32 grey>
s32 end() {
    write<u32>(0x801929dc, 0);
    while (!library::cdControl(11, 0, 0)) {}
    call(0x8017e460, 0);
    while (!library::cdControl(9, 0, 0)) {}
    call(0x801765b0);
    call(0x80176610);
    const Stack stack(8);
    for (u32 i = 0; i < 8; i++) write<u8>(stack.address() + i, read<u8>(0x8011a7b4 + i));
    call(0x80178ea0, stack.address(), grey, grey, grey);
    return 1;
}

}  // namespace

s32 game::endMovie() { return end<0>(); }

namespace {

s32 endMovieBroken() { return end<255>(); }

}  // namespace

PORT(0x80134490, endMovie, endMovieBroken)
