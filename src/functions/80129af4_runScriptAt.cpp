#include "ported.h"
#include "registry.h"

// 80129af4  s16 runScriptAt(u32 script, u32* place, u32 what)
//
// runScript (80129ab0h) with the place for the second argument given by the caller, and the slot of the task returned instead of kept. 0 means it wasn't started.
//
// Side effects: the word, the task.

using namespace game;

s16 game::runScriptAt(u32 script, Ptr<u32> place, u32 what) {
    *place = what;
    return library::startTask(0x80129db4, 0, script, place.address());
}

namespace {

// Hands over the word itself.
s16 runScriptAtBroken(u32 script, Ptr<u32> place, u32 what) {
    *place = what;
    return library::startTask(0x80129db4, 0, script, what);
}

}  // namespace

PORT(0x80129af4, runScriptAt, runScriptAtBroken)
