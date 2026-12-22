#include "ported.h"
#include "registry.h"

// 80126134  void endEvent(Scene* scene)
//
// Puts back what something going on in the room had taken: clears bits 27 and 10 of the word at +0ae8h of the scene and bit 1 of the one at +3ch, clears bit 17 of the four
// actors' flags with clearFlag17OnAll (801440e0h), and sets the halfword at 801af28ch to -1. That one would be the number of what was going on.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 bits>
void end(Ptr<Scene> scene) {
    (*scene).flags() &= ~bits;
    clearFlag17OnAll();
    write<u16>(0x801af28c, 0xffff);
    (*scene).requests() &= ~2u;
}

}  // namespace

void game::endEvent(Ptr<Scene> scene) { end<0x08000400>(scene); }

namespace {

// Forgets bit 10.
void endEventBroken(Ptr<Scene> scene) { end<0x08000000>(scene); }

}  // namespace

PORT(0x80126134, endEvent, endEventBroken)
