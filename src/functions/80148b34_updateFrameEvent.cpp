#include "ported.h"
#include "registry.h"

// 80148b34  void updateFrameEvent(Actor* actor)
//
// Follows a marker carried by the animation. actor+7ch is the address of the current animation frame, the 100-byte structure decodeFrame
// (801236a8h) writes, and the marker is on when the halfword at +60h of it has any bit set besides bit 0.
// Two bits of the flags at actor+1858h go with it: bit 4 is the marker as last seen, bit 5 is set when it comes on.
//   marker on:   sets bit 5 if bit 4 was clear, then sets bit 4
//   marker off:  adds 12 to the word at actor+174ch if bit 4 was set, then clears bit 4
// Bit 5 is never cleared here.
//
// Side effects: the flags, always written, and that word. Returns nothing.

using namespace game;

namespace {

constexpr u32 SEEN = 0x10, STARTED = 0x20;

template <u32 ignored>
void update(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    const u32 flags = actor.flags();
    if (read<u16>((*actor.frame()).base + 0x60) & ~ignored) {
        actor.flags() = flags | SEEN | (flags & SEEN ? 0 : STARTED);
    } else {
        if (flags & SEEN) actor.attack() += 12;
        actor.flags() = flags & ~SEEN;
    }
}

}  // namespace

void game::updateFrameEvent(Ptr<Actor> actor) { update<1>(actor); }

namespace {

// Takes bit 0 for a marker too.
void updateFrameEventBroken(Ptr<Actor> actor) { update<0>(actor); }

}  // namespace

PORT(0x80148b34, updateFrameEvent, updateFrameEventBroken)
