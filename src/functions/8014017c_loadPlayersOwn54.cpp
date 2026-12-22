#include "boot.h"
#include "registry.h"

// 8014017c  void loadPlayersOwn54()
//
// Loads the animations number 54 for the player, at 801c1778h, as his own: loadOwn54 (8012cbech) to the address in the word at 80191318h, and then addBlock (8012ccach) for what is there, with the number that returned and 33 animations. That number isn't looked at, and it is -1 when he has them already.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s16 count>
void load() {
    const u32 player = c_actors.address();
    const s16 index = loadOwn54(player, read<u32>(0x80191318));
    addBlock(player, read<u32>(0x80191318), index, count);
}

}  // namespace

void game::loadPlayersOwn54() { load<33>(); }

namespace {

// Leaves out the last.
void loadPlayersOwn54Broken() { load<32>(); }

}  // namespace

PORT(0x8014017c, loadPlayersOwn54, loadPlayersOwn54Broken)
