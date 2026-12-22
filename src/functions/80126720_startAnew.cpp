#include "ported.h"
#include "registry.h"

// 80126720  void startAnew(const Scene* scene, void* state)
//
// What the player has and has done, for a new game: startPlay (801268f0h) calls it with the scene and the address of its +48h. All of this is from there on:
//   +61ch, +61eh   halfwords, 0            +620h   1 or 0, whether the signed halfword at +0a9ch of the scene isn't 0            +622h   200
//   +624h, +648h, +64ch   words, 0       +628h   seven words from 801912e0h on            +644h   1
//   +6b0h, +6b4h   words, 0                +6b8h   41 pairs of halfwords, 0                                                         +75ch   41 halfwords, -1
//   +7aeh   0                                   +7b0h   12 halfwords, -1                       +7c8h   5 halfwords, 0                      +7d8h   9 pairs of words, 0
// In between clearBitIn (80127f20h) clears bits 0 to 153 of group 0, 0 to 111 of group 1, 0 to 146 of group 2 and 0 to 82 of group 3. It gets the scene.
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. Session 159 did.

using namespace game;

namespace {

template <s32 lastGroup>
void anew(u32 scene, u32 state) {
    write<u16>(state + 0x61c, 0);
    write<u16>(state + 0x61e, 0);
    write<u16>(state + 0x620, read<s16>(scene + 0xa9c) != 0);
    write<u16>(state + 0x622, 200);
    for (u32 offset : {0x624, 0x648, 0x64c}) write<u32>(state + offset, 0);
    for (u32 i = 0; i < 7; i++) write<u32>(state + 0x628 + i * 4, read<u32>(0x801912e0 + i * 4));
    write<u16>(state + 0x644, 1);
    constexpr s32 counts[4] = {154, 112, 147, lastGroup};
    for (s16 group = 0; group < 4; group++) {
        for (s16 i = 0; i < counts[group]; i++) clearBitIn(scene, i, group);
    }
    write<u32>(state + 0x6b0, 0);
    write<u32>(state + 0x6b4, 0);
    write<u16>(state + 0x7ae, 0);
    for (u32 i = 0; i < 41; i++) {
        write<u32>(state + 0x6b8 + i * 4, 0);
        write<u16>(state + 0x75c + i * 2, 0xffff);
    }
    for (u32 i = 0; i < 12; i++) write<u16>(state + 0x7b0 + i * 2, 0xffff);
    for (u32 i = 0; i < 5; i++) write<u16>(state + 0x7c8 + i * 2, 0);
    for (u32 i = 0; i < 18; i++) write<u32>(state + 0x7d8 + i * 4, 0);
}

void startAnew(u32 scene, u32 state) { anew<83>(scene, state); }

// Leaves a bit.
void startAnewBroken(u32 scene, u32 state) { anew<82>(scene, state); }

}  // namespace

PORT(0x80126720, startAnew, startAnewBroken)
