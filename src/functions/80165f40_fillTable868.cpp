#include "ported.h"
#include "registry.h"

// 80165f40  void fillTable868(Scene* scene)
//
// Copies 138 pairs of halfwords from 80193e40h on to +868h of the scene, for a new game. By setHealth (80147bfch), which writes there, the first of each is the health of somebody for as long as the game lasts.
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. Session 159 did.

using namespace game;

namespace {

template <u32 count>
void copy(u32 scene) {
    for (u32 i = 0; i < count * 2; i++) write<u16>(scene + 0x868 + i * 2, read<u16>(0x80193e40 + i * 2));
}

void fillTable868(u32 scene) { copy<138>(scene); }

// Forgets the last.
void fillTable868Broken(u32 scene) { copy<137>(scene); }

}  // namespace

PORT(0x80165f40, fillTable868, fillTable868Broken)
