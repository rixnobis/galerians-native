#include "ported.h"
#include "registry.h"

// 8011cfd0  void forgetSlots()
//
// Makes four words -1, every other one from 80190e94h on: what the slots of loadSlot (8011d0a8h) hold, by where they are.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void forget() {
    for (s32 i = 0; i < count; i++) write<u32>(0x80190e94 + i * 8, 0xffffffff);
}

}  // namespace

void game::forgetSlots() { forget<4>(); }

namespace {

// Forgets the last one.
void forgetSlotsBroken() { forget<3>(); }

}  // namespace

PORT(0x8011cfd0, forgetSlots, forgetSlotsBroken)
