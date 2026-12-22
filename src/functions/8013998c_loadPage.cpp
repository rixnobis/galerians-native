#include "projector.h"
#include "projector.h"
#include "registry.h"

// 8013998c  void loadPage(u32 number)
//
// Reads one of the pictures of the projector (see projector.h) from the archive at 801acfd8h (loadAnyhow, 8011c454h) to the address in the word at 801c15e4h, and puts it into video memory with uploadPackedPicture (80128a58h), 256 colours at palette 30977, which is (16, 484). What that tells about it goes to 801c15b0h.
// DrawSync(0) after it.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 colours>
void load(u32 number) {
    const Projector projector = c_projector;
    loadAnyhow(0x801acfd8, number, projector.file());
    uploadPackedPicture(projector.file(), 30977, colours, projector.picture().address());
    library::drawSync(0);
}

}  // namespace

void game::loadPage(u32 number) { load<256>(number); }

namespace {

void loadPageBroken(u32 number) { load<16>(number); }

}  // namespace

PORT(0x8013998c, loadPage, loadPageBroken)
