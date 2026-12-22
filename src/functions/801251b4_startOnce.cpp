#include "ported.h"
#include "registry.h"

// 801251b4  void startOnce(unused, unused, unused, u32 leftover)
//
// Unless the halfword at 801ae214h, the one resetCounter (801251f4h) zeroes, is set already, sets it to 1 and calls the library function 80184d00h with the address of a function of the
// game, 80124dd8h, and two zeros. So that halfword isn't a counter but says that something is running, and this starts it.
// The library function takes a fourth argument that isn't given, so it gets whatever was in $a3, like the tasks of updateMenu (8012906ch) and startEvent (80125fach).
//
// Side effects: the halfword, and what the library does. Returns nothing.

using namespace game;

namespace {

void start(u32 leftover) {
    write<u16>(0x801ae214, 1);
    call(0x80184d00, 0x80124dd8u, 0, 0, leftover);
}

}  // namespace

void game::startOnce(u32, u32, u32, u32 leftover) {
    if (!read<u16>(0x801ae214)) start(leftover);
}

namespace {

// Starts it again.
void startOnceBroken(u32, u32, u32, u32 leftover) { start(leftover); }

}  // namespace

PORT(0x801251b4, startOnce, startOnceBroken)
