#include "ported.h"
#include "registry.h"

// 8013b7e8  void runHandler(Scene* scene, Actor* actor)
//
// An actor's turn in a frame: its push at +17ech becomes zero, the four halfwords from +175ch on count down to zero, unless bit 10 of the scene's flags is set, and then the function whose address is at +187ch is called, if there is one, with the same two arguments.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 counters>
void run(Ptr<Scene> scene, Ptr<Actor> actor) {
    for (s32 i = 0; i < 3; i++) (*actor).push()[i] = 0;
    if (!((*scene).flags() & 0x400)) {
        const Ptr<u16> counts{actor.address() + 0x175c};
        for (s32 i = 0; i < counters; i++) {
            if (counts[i]) counts[i] -= 1;
        }
    }
    const u32 handler = read<u32>(actor.address() + 0x187c);
    if (handler) call(handler, scene, actor);
}

}  // namespace

void game::runHandler(Ptr<Scene> scene, Ptr<Actor> actor) { run<4>(scene, actor); }

namespace {

// Forgets the last counter.
void runHandlerBroken(Ptr<Scene> scene, Ptr<Actor> actor) { run<3>(scene, actor); }

}  // namespace

PORT(0x8013b7e8, runHandler, runHandlerBroken)
