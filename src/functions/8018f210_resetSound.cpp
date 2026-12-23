#include "drive.h"
#include "registry.h"

// 8018f210  void resetSound()
//
// What the sound from the disc begins with (see drive.h): clearCommands (8018fda8h), nothing asked for and nothing being done, 0 in the words at 801eb6d8h and 801eb6c8h, 0 in those at 801acb80h, 801acb68h, 801acb20h and 801acb70h, and 32767 in the one at 801acb6ch, how loud.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 loud>
void reset() {
    call(0x8018fda8);
    for (const u32 at : {drive::c_asked, drive::c_done, 0x801acb80u, 0x801acb68u, 0x801acb20u, 0x801acb70u}) write<u32>(at, 0);
    write<u32>(0x801acb6c, loud);
}

void resetSound() { reset<32767>(); }
void resetSoundBroken() { reset<32768>(); }

}  // namespace

PORT(0x8018f210, resetSound, resetSoundBroken)
