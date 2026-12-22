#include "ported.h"
#include "registry.h"

// 80130504  s16 stockOf(s16 number)
//
// Returns the signed halfword at +14h of record `number` in a table of 24-byte records at 801bfbe8h. The number is signed and not checked. Seven records, going by the
// functions that fill them; seven kinds of drug to carry would fit, and is a guess.
//
// Side effects: none.

using namespace game;

namespace {

}  // namespace

s16 game::stockOf(s16 number) { return c_stock[number].first(); }

namespace {

// Reads the other halfword.
s16 stockOfBroken(s16 number) { return c_stock[number].second(); }

}  // namespace

PORT(0x80130504, stockOf, stockOfBroken)
