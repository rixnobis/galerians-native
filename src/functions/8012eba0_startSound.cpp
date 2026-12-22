#include "ported.h"
#include "registry.h"

// 8012eba0  void startSound()
//
// Sets the library for sound up: SsInit, room for three sequences of one part each at 801bf7f8h, the clock by the vertical blank of 60 a second (SsSetTableSize, SsSetTickMode with 3), SsStart. Then the reverb: a structure at 801bf7c8h with 1 and then 6 at +0, which say what of it counts, 259 at +4, the
// kind, and zero for both depths at +8, for SpuSetReverbModeParam and SpuSetReverbDepth, the volume 127 (setVolume, 8012ec54h), SpuSetReverb(1), and 80167ca0h with 1 and 0ffffffh, which is about which voices have it. The halfwords at 80191e88h and 80191e8ah become 4.
//
// Side effects: those, and in the sound chip. Returns nothing.

using namespace game;

namespace {

template <s32 kind>
void start() {
    call(0x80168450);
    call(0x8016c380, 0x801bf7f8u, 3, 1);
    call(0x8016c5a0, 3);
    call(0x8016b210);
    const u32 reverb = 0x801bf7c8;
    write<u32>(reverb, 1);
    write<u32>(reverb + 4, kind);
    call(0x80167270, reverb);
    write<u32>(reverb, 6);
    write<u16>(reverb + 8, 0);
    write<u16>(reverb + 10, 0);
    call(0x80167c20, reverb);
    setVolume(127);
    call(0x801663c0, 1);
    call(0x80167ca0, 1, 0xffffff);
    write<u16>(0x80191e8a, 4);
    write<u16>(0x80191e88, 4);
}

}  // namespace

void game::startSound() { start<259>(); }

namespace {

// The kind without its high bit.
void startSoundBroken() { start<3>(); }

}  // namespace

PORT(0x8012eba0, startSound, startSoundBroken)
