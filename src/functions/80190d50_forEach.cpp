#include "ported.h"
#include "registry.h"

// 80190d50  s32 forEach(u32* first, u32 what, u32 argument)
//
// Calls a function for everything in a list from this one on (see insertBehind, 80190cf0h), with that and the third argument, until it returns 0 or the list is over. The function may take the one it gets out of the list: what comes next is what the one before it has next then. Returns how many times it was called and didn't return 0.
//
// Side effects: those of the function.

using namespace game;

namespace {

template <s32 start>
s32 each(u32 first, u32 what, u32 argument) {
    s32 times = start;
    for (u32 one = first; one;) {
        const u32 before = read<u32>(one + 4);
        if (!call<u32>(what, one, argument)) return times;
        const u32 next = read<u32>(before);
        times++;
        one = next == one ? read<u32>(one) : next;
    }
    return times;
}

s32 forEach(u32 first, u32 what, u32 argument) { return each<0>(first, what, argument); }
s32 forEachBroken(u32 first, u32 what, u32 argument) { return each<1>(first, what, argument); }

}  // namespace

PORT(0x80190d50, forEach, forEachBroken)
