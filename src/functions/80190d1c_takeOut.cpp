#include "ported.h"
#include "registry.h"

// 80190d1c  void takeOut(u32* one)
//
// Takes something out of a list, see insertBehind (80190cf0h). Its own two words stay as they are.
//
// Side effects: the words of its neighbours. Returns nothing.

using namespace game;

namespace {

template <bool back>
void take(Ptr<u32> one) {
    write<u32>(one[1], one[0]);
    if (one[0] && back) write<u32>(one[0] + 4, one[1]);
}

void takeOut(Ptr<u32> one) { take<true>(one); }

// Doesn't tell the next one.
void takeOutBroken(Ptr<u32> one) { take<false>(one); }

}  // namespace

PORT(0x80190d1c, takeOut, takeOutBroken)
