#include "ported.h"
#include "registry.h"

// 8011d0a8  void loadSlot(s16 slot, s16 number)
//
// loadIntoSlot (8011cffch), and nothing else.
//
// Side effects: that one's. Returns nothing.

using namespace game;

namespace {

}  // namespace

void game::loadSlot(s16 slot, s16 number) { loadIntoSlot(slot, number); }

namespace {

// Has the two the other way around.
void loadSlotBroken(s16 slot, s16 number) { loadIntoSlot(number, slot); }

}  // namespace

PORT(0x8011d0a8, loadSlot, loadSlotBroken)
