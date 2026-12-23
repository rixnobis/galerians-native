#include "ported.h"
#include "registry.h"

// 8018f534  void sendVolume()
//
// If the word at 801eb6c8h isn't 0, setStreamVolume (80165764h) gets the product of the words at 801acb70h and 801acb74h, divided by 32767. See setOwnVolume (8018f454h).
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

// Divided by 32767, toward zero.
template <s32 whole>
s32 level() { return read<s32>(0x801acb70) * read<s32>(0x801acb74) / whole; }

template <s32 whole>
void send() {
    if (read<u32>(0x801eb6c8)) call(0x80165764, level<whole>());
}

void sendVolume() { send<32767>(); }
void sendVolumeBroken() { send<32000>(); }

}  // namespace

PORT(0x8018f534, sendVolume, sendVolumeBroken)
