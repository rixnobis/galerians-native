#include "ported.h"
#include "registry.h"

// 80164968  void loadDiscPictures()
//
// Reads file 37 of the archive at 801ace30h to the address in the word at 80191310h, with loadFile (8011c1a4h), and sends the five pictures in it (fileIn, 80165bcch) to video memory, one after the other: uploadPackedPicture (80128a58h) with 256 colours and the palette in every other halfword from 801939c0h on, and what it says about each goes to 16 bytes from 801ccac0h on. It waits for each with DrawSync.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void load() {
    const Ref<u32> pack{0x80191310};
    loadFile(0x801ace30, 37, pack);
    for (s32 i = 0; i < count; i++) {
        uploadPackedPicture(fileIn(pack, i), read<u16>(0x801939c0 + i * 4), 256, 0x801ccac0 + i * 16);
        library::drawSync(0);
    }
}

}  // namespace

void game::loadDiscPictures() { load<5>(); }

namespace {

// Leaves out the last one.
void loadDiscPicturesBroken() { load<4>(); }

}  // namespace

PORT(0x80164968, loadDiscPictures, loadDiscPicturesBroken)
