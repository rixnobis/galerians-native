#include "ported.h"
#include "registry.h"

// 80146a6c  void runThing(Scene* scene, Thing* thing)
//
// A thing's turn in a frame, like runHandler (8013b7e8h) for an actor: the three words at +9d8h become zero, and the function whose address is at +0a14h is called with the same two arguments. There always has to be one: the branch around the call is for a condition that is
// never true.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void run(Ptr<Scene> scene, Ptr<Thing> thing) {
    for (s32 i = 0; i < count; i++) (*thing).push()[i] = 0;
    call(u32((*thing).handler()), scene, thing);
}

}  // namespace

void game::runThing(Ptr<Scene> scene, Ptr<Thing> thing) { run<3>(scene, thing); }

namespace {

void runThingBroken(Ptr<Scene> scene, Ptr<Thing> thing) { run<2>(scene, thing); }

}  // namespace

PORT(0x80146a6c, runThing, runThingBroken)
