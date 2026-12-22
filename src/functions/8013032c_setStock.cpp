#include "ported.h"
#include "registry.h"

// 8013032c  void setStock(const s16* values)
//
// Sets what stockOf (80130504h) returns, for the seven records in order, and stops at the first negative value, which is not stored. The records after it keep
// what they have.
//
// Side effects: those halfwords. Returns nothing.

using namespace game;

namespace {

}  // namespace

void game::setStock(Ptr<s16> values) {
    for (s32 i = 0; i < 7 && values[i] >= 0; i++) c_stock[i].first() = s16(values[i]);
}

namespace {

// Skips a negative value and goes on.
void setStockBroken(Ptr<s16> values) {
    for (s32 i = 0; i < 7; i++) {
        if (values[i] >= 0) c_stock[i].first() = s16(values[i]);
    }
}

}  // namespace

PORT(0x8013032c, setStock, setStockBroken)
