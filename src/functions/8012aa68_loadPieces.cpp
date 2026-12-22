#include "ported.h"
#include "registry.h"

// 8012aa68  void loadPieces(unused, u32 leftover, u32 leftover, u32 leftover)
//
// Loads the sequence the pieces of the screens are made from (see startPiece, 8012aad0h), whose address is in the word at 80191468h. If there is one already it is given back first (releaseSequence, 8012c10ch), and the word becomes zero. Then file 3 of the archive at 801ace30h is read to the address in the word at 80191318h (loadAnyhow, 8011c454h)
// and createSequence (8012c1c4h) makes one of it, with the list of places at 8019146ch.
// releaseSequence passes on three arguments, which this one leaves as they are.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 file>
void load(u32 b, u32 c, u32 d) {
    const Ref<u32> sequence{0x80191468}, room{0x80191318};
    if (sequence) {
        releaseSequence(sequence, b, c, d);
        write<u32>(sequence.address(), 0);
    }
    loadAnyhow(0x801ace30, file, room);
    write<u32>(sequence.address(), createSequence(room, 0x8019146c));
}

}  // namespace

void game::loadPieces(u32, u32 b, u32 c, u32 d) { load<3>(b, c, d); }

namespace {

// Reads the file after it.
void loadPiecesBroken(u32, u32 b, u32 c, u32 d) { load<4>(b, c, d); }

}  // namespace

PORT(0x8012aa68, loadPieces, loadPiecesBroken)
