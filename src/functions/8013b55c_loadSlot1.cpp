#include "ported.h"
#include "registry.h"

// 8013b55c  s32 loadSlot1(s16 number)
//
// loadSlot (8011d0a8h) for slot 1. Returns 1.
//
// Side effects: those of loadSlot.

using namespace game;

namespace {

template <s16 slot>
s32 loadTo(s16 number) {
    loadSlot(slot, number);
    return 1;
}

s32 loadSlot1(s16 number) { return loadTo<1>(number); }

// Takes the one after it.
s32 loadSlot1Broken(s16 number) { return loadTo<2>(number); }

}  // namespace

PORT(0x8013b55c, loadSlot1, loadSlot1Broken)
