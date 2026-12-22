#include "ported.h"
#include "registry.h"

// 80144148  s32 isWeak(const Actor* actor)
//
// Whether the health of an actor, the signed halfword at +1824h, is at most the one at +1826h, when that isn't 0: 1 or 0.
//
// Side effects: none.
//
// No session has called it.

using namespace game;

namespace {

template <s32 more>
s32 weak(u32 actor) {
    const s16 limit = read<s16>(actor + 0x1826);
    return limit && limit + more >= read<s16>(actor + 0x1824);
}

s32 isWeak(u32 actor) { return weak<0>(actor); }

// A bit earlier.
s32 isWeakBroken(u32 actor) { return weak<1>(actor); }

}  // namespace

PORT(0x80144148, isWeak, isWeakBroken)
