#include "ported.h"
#include "registry.h"

// 801303d8  void setAllStock(s16 value)
//
// Sets the seven records of stockOf (80130504h): the halfword setStock (8013032ch) sets to zero in all of them, and the one setSecondStock (801303a0h) sets to value, unless that is
// negative, in which case those stay as they are.
//
// Side effects: those halfwords. Returns nothing.

using namespace game;

namespace {

template <s16 first>
void setAll(s16 value) {
    for (s32 i = 0; i < 7; i++) c_stock[i].first() = first;
    for (s32 i = 0; i < 7 && value >= 0; i++) c_stock[i].second() = value;
}

}  // namespace

void game::setAllStock(s16 value) { setAll<0>(value); }

namespace {

// Starts with one of each.
void setAllStockBroken(s16 value) { setAll<1>(value); }

}  // namespace

PORT(0x801303d8, setAllStock, setAllStockBroken)
