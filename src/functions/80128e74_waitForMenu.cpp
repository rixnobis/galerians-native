#include "ported.h"
#include "registry.h"

// 80128e74  void waitForMenu()
//
// Waits for the next frame (8018539ch), and goes on doing so until menuState (80128e64h) is zero: until no menu is open or asked for.
//
// Side effects: none of its own. Returns nothing.

using namespace game;

namespace {

template <bool atLeastOne>
void wait() {
    if (atLeastOne) library::nextFrame();
    while (read<s16>(0x80191340)) library::nextFrame();
}

void waitForMenu() { wait<true>(); }

// Doesn't wait at all when there is no menu.
void waitForMenuBroken() { wait<false>(); }

}  // namespace

PORT(0x80128e74, waitForMenu, waitForMenuBroken)
