#include "ported.h"
#include "registry.h"

// 80134758  void loadMenuPictures()
//
// Loads the pictures of the menus. File 54 of the archive at 801acfd8h is read to the address in the word at 80191318h (loadAnyhow, 8011c454h); it is a pack of pictures. The list at 80192af4h, 24 bytes each and at its end one without a palette, says which of them (fileIn, 80165bcch) go to video memory, by the halfword at +0, and with which palette,
// the one at +2; 16 colours each. uploadPackedPicture (80128a58h) does it and tells about them in the 16 bytes at +8 of the entry, and DrawSync(0) follows each. The number of the entry and its address are kept in the words at 801c0020h and 801c0024h.
// Then the sequence whose address is in the word at 80192d04h is given back, if there is one (releaseSequence, 8012c10ch), and made again of file 55 (createSequence, 8012c1c4h), with the list of places at 80192d08h.
// releaseSequence passes on three arguments that are what DrawSync leaves here; the port has zeros there.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 colours>
void load() {
    const u32 archive = 0x801acfd8;
    const Ref<u32> room{0x80191318}, sequence{0x80192d04}, entry{0x801c0024};
    const Ref<s32> i{0x801c0020};
    loadAnyhow(archive, 54, room);
    for (write<s32>(i.address(), 0);; write<s32>(i.address(), i + 1)) {
        write<u32>(entry.address(), 0x80192af4 + i * 24);
        if (!read<u16>(entry + 2)) break;
        uploadPackedPicture(fileIn(room, read<u16>(entry)), read<u16>(entry + 2), colours, entry + 8);
        library::drawSync(0);
    }
    if (sequence) releaseSequence(sequence, 0, 0, 0);
    loadAnyhow(archive, 55, room);
    write<u32>(sequence.address(), createSequence(room, 0x80192d08));
}

}  // namespace

void game::loadMenuPictures() { load<16>(); }

namespace {

// Has one colour missing.
void loadMenuPicturesBroken() { load<15>(); }

}  // namespace

PORT(0x80134758, loadMenuPictures, loadMenuPicturesBroken)
