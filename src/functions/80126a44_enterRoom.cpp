#include "ported.h"
#include "registry.h"

// 80126a44  void enterRoom(Scene* scene)
//
// The scene gets the number of the next room, the halfword at 801912dch (setNextRoom, 80126708h), at +4, and a zero in the word at +8. Then prepareMap (80162394h) for that number.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 cleared>
void enter(u32 scene) {
    const s16 room = read<s16>(0x801912dc);
    write<u32>(scene + 8, cleared);
    write<u16>(scene + 4, room);
    prepareMap(scene, room);
}

}  // namespace

void game::enterRoom(u32 scene) { enter<0>(scene); }

namespace {

void enterRoomBroken(u32 scene) { enter<1>(scene); }

}  // namespace

PORT(0x80126a44, enterRoom, enterRoomBroken)
