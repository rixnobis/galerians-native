#include "ported.h"
#include "registry.h"

// 8012a76c  void makeYesNo(YesNo* box, u32, u32 leftover, u32 leftover)
//
// Prepares a question with two answers, as drawYesNo (8012a864h) and answerYesNo (8012a9cch) have it: four lines, 20 bytes each from the start on, with 8017d400h and SetShadeTex(1), of which only the first and the third are drawn; the text at +5ch, step 54 of the sequence whose address is in the word at 80191468h, with createPlayer (8012c314h), which gets two
// leftover arguments; the halfword at +54h 0, and the first answer chosen, +56h being 1.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u16 chosen>
void make(u32 box, u32 c, u32 d) {
    write<u32>(box + 0x5c, createPlayer(read<u32>(0x80191468), 54, c, d));
    for (u32 line = box; line < box + 80; line += 20) {
        library::setShadedLine(line);
        library::setShadeTexture(line, 1);
    }
    write<u16>(box + 0x54, 0);
    write<u16>(box + 0x56, chosen);
}

}  // namespace

void game::makeYesNo(u32 box, u32, u32 c, u32 d) { make<1>(box, c, d); }

namespace {

void makeYesNoBroken(u32 box, u32, u32 c, u32 d) { make<0>(box, c, d); }

}  // namespace

PORT(0x8012a76c, makeYesNo, makeYesNoBroken)
