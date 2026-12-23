#include "ported.h"
#include "registry.h"

// 8018f2f0  u32 stopRequest()
//
// Asks for the sound from the disc to end. By the word at 801eb6c8h, which says what the drive is doing for it: with 0 and 1 there is nothing to be done, and the result is 1. With 2, playing, the request at 801eb6d8h becomes 3, and the three words behind it 0. The result is 0 then, and for everything else.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 request>
u32 stop() {
    const u32 state = read<u32>(0x801eb6c8);
    if (state == 1 || !state) return 1;
    if (state == 2) {
        for (const u32 i : {4, 8, 12}) write<u32>(0x801eb6d8 + i, 0);
        write<u32>(0x801eb6d8, request);
    }
    return 0;
}

u32 stopRequest() { return stop<3>(); }
u32 stopRequestBroken() { return stop<2>(); }

}  // namespace

PORT(0x8018f2f0, stopRequest, stopRequestBroken)
