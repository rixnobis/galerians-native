#include "ported.h"
#include "registry.h"

// 8013b5bc  void setOwnHandler(Actor* actor, u32 handler)
//
// Stores the address of the actor's handler in both places clearHandlers (8013b584h) zeroes: the word at +187ch, and the one for the actor's number, the signed halfword at +0, in the array at 801c1768h.
// setHandler (8013b7b4h) changes only the first, so the second keeps the actor's usual one, I think.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool both>
void set(Ptr<s16> actor, u32 handler) {
    write<u32>(0x801c1768 + *actor * 4, handler);
    if (both) write<u32>(actor.address() + 0x187c, handler);
}

}  // namespace

void game::setOwnHandler(Ptr<s16> actor, u32 handler) { set<true>(actor, handler); }

namespace {

// Leaves the first.
void setOwnHandlerBroken(Ptr<s16> actor, u32 handler) { set<false>(actor, handler); }

}  // namespace

PORT(0x8013b5bc, setOwnHandler, setOwnHandlerBroken)
