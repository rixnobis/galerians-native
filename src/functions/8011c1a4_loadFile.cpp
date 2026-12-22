#include "ported.h"
#include "registry.h"

// 8011c1a4  u32 loadFile(File* file, void* to, u32 size)
//
// Reads a file and waits for it: finishFrame (80185a7ch) until 8018f254h says that files can be read, and then 8018e418h with the three arguments.
// In between the original makes a message for the developer, "LoadFileBlocking:" with the name, which is at +4 of the file, and the two numbers, and hands it to 80165ee4h, which does nothing: the port leaves that out. When isBusy (801654a8h) isn't zero, 8012b604h is called with the text
// "LoadFileBlocking while XA Playin...". No session has called that one, and it stays in the guest.
//
// Side effects: those. Returns what 8018e418h returns; the one caller that doesn't throw it away leaves with it itself.

using namespace game;

namespace {

template <u32 text>
u32 load(u32 file, u32 to, u32 size) {
    while (!library::filesReady()) library::finishFrame();
    if (isBusy()) call(0x8012b604, text);
    return library::readFile(file, to, size);
}

u32 loadFile(u32 file, u32 to, u32 size) { return load<0x8011a020>(file, to, size); }

u32 loadFileBroken(u32 file, u32, u32 size) { return load<0x8011a020>(file, 0, size); }

}  // namespace

PORT(0x8011c1a4, loadFile, loadFileBroken)
