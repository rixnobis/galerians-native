#include "ported.h"
#include "registry.h"

// 8012b3e4  void startTaskOnce()
//
// Unless the word at 8019179ch is set already, sets it to 1 and starts a task with the function 8012b434h of the game, in the first free slot and with zeros for arguments.
// What that task does isn't visible from here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool always>
void start() {
    if (!always && read<u32>(0x8019179c)) return;
    write<u32>(0x8019179c, 1);
    library::startTask(0x8012b434, 0, 0, 0);
}

}  // namespace

void game::startTaskOnce() { start<false>(); }

namespace {

// Starts another.
void startTaskOnceBroken() { start<true>(); }

}  // namespace

PORT(0x8012b3e4, startTaskOnce, startTaskOnceBroken)
