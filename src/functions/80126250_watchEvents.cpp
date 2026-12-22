#include "effects.h"
#include "registry.h"

// 80126250  void watchEvents(Scene* scene)
//
// The task startRoom (80126a78h) starts for a room: every frame (nextFrame, 8018539ch) checkEvents (801262a8h) with cause 0, for what goes off by where the player is. It leaves that out in a frame in which bit 5 of the word at +0ae8h of the scene is set.
// It ends after a check when bit 2 of that word is set, which is when the room is left. With bit 5 set as well it goes on.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 cause>
void watch(Ptr<Scene> scene) {
    const Ref<u32> flags{scene.address() + 0xae8};
    do {
        do {
            library::nextFrame();
        } while (flags & 0x20);
        checkEvents(scene, cause);
    } while (!(flags & 4));
}

void watchEvents(Ptr<Scene> scene) { watch<0>(scene); }

// For another cause.
void watchEventsBroken(Ptr<Scene> scene) { watch<1>(scene); }

}  // namespace

PORT(0x80126250, watchEvents, watchEventsBroken)
