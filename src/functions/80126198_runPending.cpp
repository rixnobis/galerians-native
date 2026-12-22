#include "ported.h"
#include "registry.h"

// 80126198  void runPending(Scene* scene)
//
// Starts what was asked for, once nothing of the kind is going on: when bit 2 of the word at +40h of the scene is set and bit 2 of the one at +3ch isn't, moves the bit, that is, clears the first and
// sets the second, and calls runScriptAt (80129af4h) with the scene, the word at 801af288h for the place and the word at +44h of the scene for what goes there.
// So that function's first argument, which I called a script, is the scene here.
// The one at +3ch is the bit isAllowed (80126200h) refuses for.
//
// Side effects: the two words, and those of runScriptAt. Returns nothing.

using namespace game;

namespace {

template <bool waits>
void run(Ptr<Scene> pointer) {
    const Scene scene = *pointer;
    const Ref<u32> wanted{scene.base + 0x40};
    if (!(wanted & 4)) return;
    if (waits && (scene.requests() & 4)) return;
    const u32 what = read<u32>(scene.base + 0x44);
    write<u32>(scene.base + 0x40, wanted & ~4u);
    scene.requests() |= 4;
    runScriptAt(scene.base, Ptr<u32>(0x801af288), what);
}

}  // namespace

void game::runPending(Ptr<Scene> scene) { run<true>(scene); }

namespace {

// Doesn't wait for the one before to be over.
void runPendingBroken(Ptr<Scene> scene) { run<false>(scene); }

}  // namespace

PORT(0x80126198, runPending, runPendingBroken)
