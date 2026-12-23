#include "ported.h"
#include "registry.h"

// 80185bc8  u32 nextNumber(u16 number)
//
// One step of a generator of random numbers: 109 times the number, plus 1021, of which the low 16 bits are the result.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 more>
u32 step(u16 number) { return u16(number * 109 + more); }

u32 nextNumber(u16 number) { return step<1021>(number); }
u32 nextNumberBroken(u16 number) { return step<1019>(number); }

}  // namespace

PORT(0x80185bc8, nextNumber, nextNumberBroken)
