#include "ported.h"
#include "registry.h"

// 8018f454  void setOwnVolume(s32 volume)
//
// Sets how loud the piece of sound that plays is by itself, the word at 801acb74h. If the word at 801eb6c8h isn't 0, setStreamVolume (80165764h) gets the product of that and the word at 801acb70h, how loud all of them are, divided by 32767.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

// Divided by 32767, toward zero.
template <s32 whole>
s32 level() { return read<s32>(0x801acb70) * read<s32>(0x801acb74) / whole; }

template <s32 whole>
void set(s32 volume) {
    write<s32>(0x801acb74, volume);
    if (read<u32>(0x801eb6c8)) call(0x80165764, level<whole>());
}

void setOwnVolume(s32 volume) { set<32767>(volume); }
void setOwnVolumeBroken(s32 volume) { set<32000>(volume); }

}  // namespace

PORT(0x8018f454, setOwnVolume, setOwnVolumeBroken)
