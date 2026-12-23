#include "ported.h"
#include "registry.h"

// 8018fe08  void askPlace()
//
// Keeps asking the drive where it is, while the word at 801acb2ch isn't 0. CdReady(1) (80173184h) says what came: only with 2, a command is done, there is more. If the last command, by CdLastCom (80173060h), was 17, CdlGetlocP, the place from the disc's first sector on, at +5 of the answer, goes to the word at 801acb30h as a number of sectors (CdPosToInt, 801775d4h). Then CdControlF (80173328h) asks with 17 again.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 where>
void ask() {
    if (!read<u32>(0x801acb2c)) return;
    const Stack answer(8);
    if (call<s32>(0x80173184, 1, answer.address()) != 2) return;
    if (call<s32>(0x80173060) == 17) write<u32>(0x801acb30, call<u32>(0x801775d4, answer.address() + where));
    call(0x80173328, 17, 0);
}

void askPlace() { ask<5>(); }

// The place in the track.
void askPlaceBroken() { ask<2>(); }

}  // namespace

PORT(0x8018fe08, askPlace, askPlaceBroken)
