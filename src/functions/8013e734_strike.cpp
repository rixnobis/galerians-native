#include "ported.h"
#include "registry.h"

// 8013e734  s32 strike(Actor* actor, unused, unused, u32 leftover)
//
// An attack while it can hit, state 3. takeHit (801404b4h) first: after a hit the result is 1, else 0. As long as the frame of the animation has a part that strikes, by the halfword at +60h of it without bit 0, nothing. After that it looks at the frames from this one on, 100 bytes each: when there is another
// with one before the last, which has bit 15 at +62h, the state becomes 2 again, and else 4. The last frame itself isn't asked.
//
// Side effects: the state, and those of takeHit.

using namespace game;

namespace {

template <u16 parts>
s32 strikeOn(u32 base, u32 leftover) {
    const Actor actor{base};
    if (takeHitWith(base, base, leftover)) return 1;
    u32 frame = (*actor.frame()).base;
    if (read<u16>(frame + 0x60) & parts) return 0;
    while (!(read<u16>(frame + 0x62) & 0x8000)) {
        if (read<u16>(frame + 0x60) & parts) {
            actor.state() = 2;
            return 0;
        }
        frame += 100;
    }
    actor.state() = 4;
    return 0;
}

}  // namespace

s32 game::strike(u32 actor, u32, u32, u32 leftover) { return strikeOn<0xfffe>(actor, leftover); }

namespace {

// Counts bit 0.
s32 strikeBroken(u32 actor, u32, u32, u32 leftover) { return strikeOn<0xffff>(actor, leftover); }

}  // namespace

PORT(0x8013e734, strike, strikeBroken)
