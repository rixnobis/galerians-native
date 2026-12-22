#include "ported.h"
#include "registry.h"

// 8011c2a4  u32 loadMeanwhile(Archive* archive, u32 number, void* to)
//
// Reads a file out of an archive, by its number, and lets the other tasks go on until it is there. It is startLoading (8011c39ch) but for two things: until files can be read it waits with nextFrame (8018539ch) and not with finishFrame, and at the end it waits, with nextFrame as well, until
// sceneState (8011c38ch) is zero, which 8011c294h does when the file is done, and then for one frame more.
// The text for what must not happen is another one, "LoadFile while XA Playing", and the message for the developer, "LoadFile:%s,%d:%08X", is left out here as in startLoading.
//
// Side effects: those. Returns what 8018e484h returned; at two of the seven places that call it the caller leaves with it.

using namespace game;

namespace {

template <s32 more>
u32 load(u32 archive, u32 number, u32 to) {
    while (!library::filesReady()) library::nextFrame();
    if (isBusy()) call(0x8012b604, 0x8011a05cu);
    claimLoader();
    const u32 result = library::startReading(archive, number, to, 0x8011c294);
    while (sceneState()) library::nextFrame();
    for (s32 i = 0; i < more; i++) library::nextFrame();
    return result;
}

}  // namespace

u32 game::loadMeanwhile(u32 archive, u32 number, u32 to) { return load<1>(archive, number, to); }

namespace {

// Leaves out the last frame.
u32 loadMeanwhileBroken(u32 archive, u32 number, u32 to) { return load<0>(archive, number, to); }

}  // namespace

PORT(0x8011c2a4, loadMeanwhile, loadMeanwhileBroken)
