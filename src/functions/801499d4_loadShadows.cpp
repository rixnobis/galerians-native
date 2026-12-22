#include "ported.h"
#include "registry.h"

// 801499d4  void loadShadows(void* to)
//
// prepareShadows (8014971ch), and then the picture for them: file 9 of the archive at 801ace30h is read to the address given (loadAnyhow, 8011c454h) and goes to video memory with uploadPackedPicture (80128a58h), 256 colours at palette 32192, which is (0, 503). What that tells about it goes to the stack and isn't used.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 colours>
void load(u32 to) {
    prepareShadows();
    loadAnyhow(0x801ace30, 9, to);
    const Stack information(16);
    uploadPackedPicture(to, 32192, colours, information.address());
}

}  // namespace

void game::loadShadows(u32 to) { load<256>(to); }

namespace {

// Leaves out all but the first 16.
void loadShadowsBroken(u32 to) { load<16>(to); }

}  // namespace

PORT(0x801499d4, loadShadows, loadShadowsBroken)
