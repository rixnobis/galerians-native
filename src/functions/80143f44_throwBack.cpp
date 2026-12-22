#include "ported.h"
#include "registry.h"

// 80143f44  void throwBack(Actor* actor)
//
// Throws an actor backwards and up: the three words at +17f8h become 4 times the sine of half a turn, 20000 and 4 times its cosine, in 4096ths each and divided by 1024 toward zero, that is 0, 20000 and -4. The speed at +74h is 100, the animation 42 (setAnimation, 8012d2b4h) and the state 18.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 up>
void thrown(u32 base) {
    const Actor actor{base};
    actor.motion()[1] = up;
    actor.motion()[0] = library::rsin(-2048) / 1024;
    actor.motion()[2] = library::rcos(-2048) / 1024;
    write<u16>(base + 0x74, 100);
    giveAnimation(base, 42);
    actor.state() = 18;
}

void throwBack(u32 actor) { thrown<20000>(actor); }

// Not as high.
void throwBackBroken(u32 actor) { thrown<19999>(actor); }

}  // namespace

PORT(0x80143f44, throwBack, throwBackBroken)
