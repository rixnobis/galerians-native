#include "ported.h"
#include "registry.h"

// 8011c39c  u32 startLoading(Archive* archive, u32 number, void* to)
//
// Starts reading a file out of an archive, by its number, and doesn't wait for the end: like loadFile (8011c1a4h) up to there, with another text for what must not happen ("StartLoadFile while XA Playing"), after which it never returns. Then claimLoader (8011c244h), and 8018e484h with the three arguments and the address of a function, 8011c294h,
// for when it is done.
// The message for the developer is left out here too.
//
// Side effects: those. Returns what 8018e484h returns; some callers leave with it.

using namespace game;

namespace {

template <u32 whenDone>
u32 start(u32 archive, u32 number, u32 to) {
    while (!library::filesReady()) library::finishFrame();
    if (isBusy()) call(0x8012b604, 0x8011a090u);
    claimLoader();
    return library::startReading(archive, number, to, whenDone);
}

}  // namespace

u32 game::startLoading(u32 archive, u32 number, u32 to) { return start<0x8011c294>(archive, number, to); }

namespace {

// Has nothing called at the end.
u32 startLoadingBroken(u32 archive, u32 number, u32 to) { return start<0>(archive, number, to); }

}  // namespace

PORT(0x8011c39c, startLoading, startLoadingBroken)
