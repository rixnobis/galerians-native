#include "ported.h"
#include "registry.h"

// 8011c1a4  u32 loadFile(Archive* archive, u32 number, void* to)
//
// Reads a file out of an archive, by its number, and waits for it: finishFrame (80185a7ch) until 8018f254h says that files can be read, and then 8018e418h with the three arguments.
// In between the original makes a message for the developer, "LoadFileBlocking:" with the name, which is at +4 of the archive, and the two numbers, and hands it to 80165ee4h, which does nothing: the port leaves that out. When isBusy (801654a8h) isn't zero, 8012b604h is called with the text
// "LoadFileBlocking while XA Playin...". No session has called that one, and it stays in the guest.
//
// Side effects: those. Returns what 8018e418h returns; the one caller that doesn't throw it away leaves with it itself.

using namespace game;

namespace {

template <u32 text>
u32 load(u32 archive, u32 number, u32 to) {
    while (!library::filesReady()) library::finishFrame();
    if (isBusy()) call(0x8012b604, text);
    return library::readFile(archive, number, to);
}

}  // namespace

u32 game::loadFile(u32 archive, u32 number, u32 to) { return load<0x8011a020>(archive, number, to); }

namespace {

u32 loadFileBroken(u32 archive, u32, u32 to) { return load<0x8011a020>(archive, 0, to); }

}  // namespace

PORT(0x8011c1a4, loadFile, loadFileBroken)
