#include "ported.h"
#include "registry.h"

// 8012c10c  void releaseSequence(Sequence* sequence, u32 leftover, u32 leftover, u32 leftover)
//
// Gives back the memory of a structure: that of the six addresses in its first six words, those that aren't null, and then its own, with forward2 (8016573ch). That one passes four arguments on, and here three of them are leftovers of the caller, or of the call before.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 count>
void release(u32 sequence, u32 b, u32 c, u32 d) {
    for (u32 i = 0; i < count; i++) {
        if (const u32 block = read<u32>(sequence + i * 4)) forward2(block, b, c, d);
    }
    forward2(sequence, b, c, d);
}

}  // namespace

void game::releaseSequence(u32 sequence, u32 b, u32 c, u32 d) { release<6>(sequence, b, c, d); }

namespace {

// Forgets one.
void releaseSequenceBroken(u32 sequence, u32 b, u32 c, u32 d) { release<5>(sequence, b, c, d); }

}  // namespace

PORT(0x8012c10c, releaseSequence, releaseSequenceBroken)
