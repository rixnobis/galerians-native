#include "ported.h"
#include "registry.h"

// 801464ac  void numberRecords()
//
// Gives the five records of 2584 bytes at 801c7ac0h their numbers, 0 to 4, the halfword at +0, and zeroes the halfword at 8019315ah. What the records are isn't visible from here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void numberAll() {
    write<u16>(0x8019315a, 0);
    for (s32 i = 0; i < count; i++) write<u16>(0x801c7ac0 + i * 2584, i);
}

}  // namespace

void game::numberRecords() { numberAll<5>(); }

namespace {

// Misses the last one.
void numberRecordsBroken() { numberAll<4>(); }

}  // namespace

PORT(0x801464ac, numberRecords, numberRecordsBroken)
