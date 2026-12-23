#include "drive.h"
#include "registry.h"

// 8018f590  void beginPlaying()
//
// The word at 801acb68h becomes 1, commands are under way, the one at 801acb30h, where the drive is, the sector in the one at 801eb6cch, by 8018fe88h, and sendPlay (8018f690h) follows.
//
// 8018fe88  void setPlace(u32 sector)
//
// Sets the word at 801acb30h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void setPlace(u32 sector) { write<u32>(0x801acb30, sector); }
void setPlaceBroken(u32 sector) { write<u32>(0x801acb30, sector + 1); }

template <u32 from>
void begin() {
    drive::setBusy();
    call(0x8018fe88, read<u32>(from));
    call(0x8018f690);
}

void beginPlaying() { begin<0x801eb6cc>(); }

// The last sector.
void beginPlayingBroken() { begin<0x801eb6d0>(); }

}  // namespace

PORT(0x8018fe88, setPlace, setPlaceBroken)
PORT(0x8018f590, beginPlaying, beginPlayingBroken)
