#include "ported.h"
#include "registry.h"

// 80130530  s16 secondOfStock(s16 which)
//
// Returns the signed halfword at +0ch of one of the seven records of c_stock, 24 bytes each from 801bfbe8h on. The number isn't checked.
//
// Side effects: none.
//
// No session has called it.

using namespace game;

namespace {

s16 secondOfStock(s16 which) { return c_stock[which].second(); }

// Another halfword.
s16 secondOfStockBroken(s16 which) { return c_stock[which].first(); }

}  // namespace

PORT(0x80130530, secondOfStock, secondOfStockBroken)
