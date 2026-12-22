#include "ported.h"
#include "registry.h"

// 8011f64c  void setUpPicture()
//
// Gets the picture drawPicture (8011f23ch) shows ready: from the file at the address in the word at 80191318h to (320, 0) in video memory, with 256 colours at palette 31040 (uploadPicture, 8012890ch). The palette goes to the halfword at 801ad700h, and the four packets at 801ad760h, 12 bytes each, two for each of the two frames in turn, set the texture page, with
// SetDrawMode: the one at (320, 0) for the left part and the one at (448, 0), 256 texels on, for the right one.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 second>
void setUp() {
    uploadPicture(read<u32>(0x80191318), 320, 0, 31040, 256);
    write<u16>(0x801ad700, 31040);
    for (u32 i = 0; i < 4; i++) library::setDrawMode(0x801ad760 + i * 12, 0, 1, library::texturePage(1, 0, i & 1 ? second : 320, 0), 0);
}

}  // namespace

void game::setUpPicture() { setUp<448>(); }

namespace {

void setUpPictureBroken() { setUp<384>(); }

}  // namespace

PORT(0x8011f64c, setUpPicture, setUpPictureBroken)
