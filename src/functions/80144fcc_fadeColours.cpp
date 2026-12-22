#include "ported.h"
#include "registry.h"

// 80144fcc  void fadeColours(Thing* thing, unused, unused, u32 leftover)
//
// Has a task run the function 80144e94h for the thing: hands it to the library's 80184d00h, with 0 for the slot. That function takes the first colour of setColours (80145148h) down to 70, 8 a frame, and is over then. The second argument for it isn't given and is whatever is in $a3; it doesn't look at it.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 function>
void fade(u32 thing, u32 leftover) {
    library::callInTask(function, 0, thing, leftover);
}

}  // namespace

void game::fadeColours(u32 thing, u32, u32, u32 leftover) { fade<0x80144e94>(thing, leftover); }

namespace {

// Runs another function.
void fadeColoursBroken(u32 thing, u32, u32, u32 leftover) { fade<0x80144e98>(thing, leftover); }

}  // namespace

PORT(0x80144fcc, fadeColours, fadeColoursBroken)
