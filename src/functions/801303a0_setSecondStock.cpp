#include "ported.h"
#include "registry.h"

// 801303a0  void setSecondStock(const s16* values)
//
// The same as setStock (8013032ch) for the halfword at +0ch of the records.
//
// Side effects: those halfwords. Returns nothing.

using namespace game;

namespace {

}  // namespace

void game::setSecondStock(Ptr<s16> values) {
    for (s32 i = 0; i < 7 && values[i] >= 0; i++) c_stock[i].second() = s16(values[i]);
}

namespace {

// Stops at zero too.
void setSecondStockBroken(Ptr<s16> values) {
    for (s32 i = 0; i < 7 && values[i] > 0; i++) c_stock[i].second() = s16(values[i]);
}

}  // namespace

PORT(0x801303a0, setSecondStock, setSecondStockBroken)
