#include "ported.h"
#include "registry.h"

// 8012ec54  void setVolume(int volume)
//
// Sets the volume of everything with the library's SsSetMVol, the same on both sides: the argument times the signed halfword at 801afdf6h, over ten rounded toward zero, and at most 127. So that
// halfword is a setting in tenths, the one for the volume presumably. Nothing keeps it from being negative; it goes on as 16 bits.
//
// Side effects: what the library does. Returns nothing.

using namespace game;

namespace {

template <s32 most>
void setTo(s32 volume) {
    s32 scaled = s32(u32(volume) * read<s16>(0x801afdf6)) / 10;
    if (scaled > most) scaled = most;
    library::setMasterVolume(scaled, scaled);
}

}  // namespace

void game::setVolume(s32 volume) { setTo<127>(volume); }

namespace {

// Stops one short.
void setVolumeBroken(s32 volume) { setTo<126>(volume); }

}  // namespace

PORT(0x8012ec54, setVolume, setVolumeBroken)
