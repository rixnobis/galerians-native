#include "ported.h"
#include "registry.h"

// 80190cf0  void insertBehind(u32* before, u32* one)
//
// Puts something into a list right behind something else. The first word of each is the next one, 0 at the end, and the second the one before.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool back>
void insert(Ptr<u32> before, Ptr<u32> one) {
    const u32 next = before[0];
    one[1] = before.address();
    one[0] = next;
    before[0] = one.address();
    if (one[0] && back) write<u32>(one[0] + 4, one.address());
}

void insertBehind(Ptr<u32> before, Ptr<u32> one) { insert<true>(before, one); }

// Doesn't tell the next one.
void insertBehindBroken(Ptr<u32> before, Ptr<u32> one) { insert<false>(before, one); }

}  // namespace

PORT(0x80190cf0, insertBehind, insertBehindBroken)
