#include "ported.h"
#include "registry.h"

// 8014632c  void useUpDrug(Scene* scene, const Actor* actor)
//
// Takes something from what is left of the drug in use, the word at +670h of the scene for the number in the word at +66ch, but not below zero: one in every twelfth frame, by the halfword at 801e2282h, and two while the halfword at +182eh of the actor, the power that is ready, is at the most, timesTwoHundred (80146200h).
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <s32 often>
void use(u32 scene, u32 actor) {
    if (read<u16>(0x801e2282) % often) return;
    const s32 much = read<s16>(actor + 0x182e) == timesTwoHundred() ? 2 : 1;
    const u32 left = scene + 0x670 + read<u32>(scene + 0x66c) * 4;
    const s32 now = read<s32>(left) - much;
    write<s32>(left, now < 0 ? 0 : now);
}

void useUpDrug(u32 scene, u32 actor) { use<12>(scene, actor); }

// More often.
void useUpDrugBroken(u32 scene, u32 actor) { use<6>(scene, actor); }

}  // namespace

PORT(0x8014632c, useUpDrug, useUpDrugBroken)
