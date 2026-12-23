#include "ported.h"
#include "registry.h"

// 80190528  void closeSounds(u32 list)
//
// Gives a list of pieces of sound (openSounds, 801903a4h) back to the heap. The word at 801acb4ch is 1 while this works, and 0 afterwards. First everything in the list of streams that is from it is closed, by forEach (80190d50h) from the word at 801acbach on, with 80190bd0h, which looks at that. Then the pieces, whose address is in the word at +12, when the first word is 1, and the list itself are released (8016573ch).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 kind>
void close(Ptr<u32> list) {
    Ref<u32> busy(0x801acb4c);
    busy = 1;
    call(0x80190d50, read<u32>(0x801acbac), 0x80190bd0u, list);
    if (list[0] == kind) call(0x8016573c, u32(list[3]));
    call(0x8016573c, list);
    busy = 0;
}

void closeSounds(Ptr<u32> list) { close<1>(list); }

// Keeps the pieces.
void closeSoundsBroken(Ptr<u32> list) { close<2>(list); }

}  // namespace

PORT(0x80190528, closeSounds, closeSoundsBroken)
