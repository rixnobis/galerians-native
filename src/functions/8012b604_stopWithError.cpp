#include "ported.h"
#include "registry.h"

// 8012b604  void stopWithError(const char* text)
//
// The end of the game for an error in it: makes the text at 8011a738h, "FATAL ERROR:%s", with the one given, in 256 bytes on its own stack, and hands it to 80165ee4h, which does nothing, so nobody gets to read it. Then it waits for the next picture, VSync(0), for ever. It never returns.
// Five of the six places that call it do so because something is to be read from the disc while something else still is.
//
// Side effects: its stack, and the library's.
//
// No session has called it.

using namespace game;

namespace {

template <bool stops>
void stop(u32 text) {
    const Stack stack(280);
    library::format(stack.address() + 16, 0x8011a738, text);
    do library::vSync(0); while (stops);
}

void stopWithError(u32 text) { stop<true>(text); }

// Comes back.
void stopWithErrorBroken(u32 text) { stop<false>(text); }

}  // namespace

PORT(0x8012b604, stopWithError, stopWithErrorBroken)
