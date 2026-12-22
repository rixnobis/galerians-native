#include "ported.h"
#include "registry.h"

// 801291dc  void closeMenu(Scene* scene)
//
// Gives the game back after something that had stopped it: clearFlag17OnAll (801440e0h), bit 10 of the word at +0ae8h of the scene cleared, requestShade, and the halfword at
// 80191340h zeroed, which is one of those wantsAction12 (80128ea4h) looks at before it lets a menu open. A menu is what the callers suggest.
//
// 801239f8  void requestShade()
//
// Sets the halfword at 801adc88h to 1.
//
// Side effects: those. Neither returns anything.

using namespace game;

void game::requestShade() { write<u16>(0x801adc88, 1); }

namespace {

// Adds one instead.
void requestShadeBroken() { write<u16>(0x801adc88, read<u16>(0x801adc88) + 1); }

template <bool reopens>
void close(Ptr<Scene> scene) {
    clearFlag17OnAll();
    (*scene).flags() &= ~0x400u;
    requestShade();
    if (reopens) write<u16>(0x80191340, 0);
}

}  // namespace

void game::closeMenu(Ptr<Scene> scene) { close<true>(scene); }

namespace {

// Leaves the last halfword.
void closeMenuBroken(Ptr<Scene> scene) { close<false>(scene); }

}  // namespace

PORT(0x801239f8, requestShade, requestShadeBroken)
PORT(0x801291dc, closeMenu, closeMenuBroken)
