#include "ported.h"
#include "registry.h"

// 8013003c  void clearSounds()
//
// Forgets all the sounds stopAll (80130764h) goes through: their number at 801bfc90h becomes 0, and in all seven records of 24 bytes at 801bfbe8h the word at +0 and the halfwords at +6, +0ah, +12h and +14h become 0
// and those at +4, +8 and +16h become -1. The ones at +0ch, +0eh and +10h stay; the first of those is what storeSecond (80130364h) sets.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void clear() {
    write<u16>(0x801bfc90, 0);
    for (s32 i = 0; i < count; i++) {
        const u32 record = 0x801bfbe8 + i * 24;
        write<u32>(record, 0);
        for (u32 offset : {6, 0xa, 0x12, 0x14}) write<u16>(record + offset, 0);
        for (u32 offset : {4, 8, 0x16}) write<u16>(record + offset, 0xffff);
    }
}

}  // namespace

void game::clearSounds() { clear<7>(); }

namespace {

// Misses the last one.
void clearSoundsBroken() { clear<6>(); }

}  // namespace

PORT(0x8013003c, clearSounds, clearSoundsBroken)
