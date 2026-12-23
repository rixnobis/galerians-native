#include "ported.h"
#include "registry.h"

// 8018f358  void playRequest(u32 what, u32 from, u32 last)
//
// Asks for sound from the disc: request 2 in the word at 801eb6d8h, and behind it from which sector, up to which one, and what, in the order second, third and first argument. (This said "how long" for the third when it was tested. runSound, 8018eed4h, compares it with where the drive is.) Before that it writes the text at 8011c164h with the second and third one, and the first, into 256 bytes of its own stack, which nobody gets to see.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 request>
void ask(u32 what, u32 from, u32 last) {
    const Stack stack(256);
    call(0x8017d630, stack.address(), 0x8011c164u, from, last, what);
    write<u32>(0x801eb6dc, from);
    write<u32>(0x801eb6e0, last);
    write<u32>(0x801eb6e4, what);
    write<u32>(0x801eb6d8, request);
}

void playRequest(u32 what, u32 from, u32 last) { ask<2>(what, from, last); }
void playRequestBroken(u32 what, u32 from, u32 last) { ask<3>(what, from, last); }

}  // namespace

PORT(0x8018f358, playRequest, playRequestBroken)
