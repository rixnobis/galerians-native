#include "ported.h"
#include "registry.h"

// 80129bb8  void loadLetters()
//
// Loads the picture with the letters of all texts, and the pieces of the screens. File 4 of the archive at 801ace30h is read to the address in the word at 80191318h (loadAnyhow, 8011c454h) and goes to (704, 256) in video memory with 256 colours at palette 32640 (uploadPicture, 8012890ch). The texture page that returns is the
// one the texts are drawn from, the halfword at 801afedch (c_layout). DrawSync(0), loadPieces (8012aa68h), and DrawSync(0) again.
// loadPieces passes on three arguments that are what DrawSync leaves here; the port has zeros there.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 colours>
void load() {
    const Ref<u32> room{0x80191318};
    loadAnyhow(0x801ace30, 4, room);
    write<u16>(0x801afedc, uploadPicture(room, 704, 256, 32640, colours));
    library::drawSync(0);
    loadPieces(0, 0, 0, 0);
    library::drawSync(0);
}

}  // namespace

void game::loadLetters() { load<256>(); }

namespace {

// Uploads the first 16 only.
void loadLettersBroken() { load<16>(); }

}  // namespace

PORT(0x80129bb8, loadLetters, loadLettersBroken)
