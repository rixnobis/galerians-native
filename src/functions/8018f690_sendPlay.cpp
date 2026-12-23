#include "drive.h"
#include "registry.h"

// 8018f690  void sendPlay()
//
// Tells the drive to play what is asked for (see drive.h). The word at 801acb80h becomes 2 and the one at 801acb70h, how loud, 0, for sendVolume (8018f534h). CdIntToPos (801774d0h) makes a place of the sector in the word at 801eb6cch, whose fourth byte becomes 0. The mode is c8h, then come three commands: 13, CdlSetfilter, for file 1 and the channel in the low byte of the word at 801eb6d4h, 12, CdlDemute, and 27, CdlReadS, with the place.
// runCommands (8018fc88h) gets playWasSent (8018f860h) and 32.
// The filter has two bytes, and addCommand (8018fb14h) takes four. The other two are what was in that place of the stack, 48 bytes long, at +18 and +19; the place is at +24.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 mode>
void play() {
    const Stack stack(48);
    const u32 filter = stack.address() + 16, place = stack.address() + 24;
    write<u32>(0x801acb80, 2);
    write<u32>(0x801acb70, 0);
    call(0x8018f534);
    call(0x801774d0, read<u32>(0x801eb6cc), place);
    write<u8>(place + 3, 0);
    write<u8>(filter, 1);
    write<u8>(filter + 1, read<u8>(0x801eb6d4));
    drive::setMode(mode);
    drive::add(13, filter);
    drive::add(12);
    drive::add(27, place);
    drive::run(0x8018f860, 32);
}

void sendPlay() { play<0xc8>(); }

// Without the filter.
void sendPlayBroken() { play<0xc0>(); }

}  // namespace

PORT(0x8018f690, sendPlay, sendPlayBroken)
