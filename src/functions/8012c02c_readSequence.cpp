#include "ported.h"
#include "registry.h"

// 8012c02c  void readSequence(Reader* reader, Sequence* sequence)
//
// Reads a sequence from a stream, piece by piece. The word at 801aff58h gets its address, for the functions that read the pieces. Then, again and again, the next 16 bits (next16, 8012b6e4h) say what comes:
//   2  the end        3  readPalettes (8012b90ch)     4  readPaletteNumbers (8012ba38h)    5  readSteps (8012bb60h)
//   6  readPieces (8012bca4h)      7  readColours (8012bee4h)       14  readPlaces (8012bf90h)
// Anything else is passed over, as the 16 bits it is.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 end>
void readAll(u32 reader, u32 sequence) {
    write<u32>(0x801aff58, sequence);
    for (;;) {
        switch (s16(next16(reader))) {
            case end:
                return;
            case 3:
                readPalettes(reader);
                break;
            case 4:
                readPaletteNumbers(reader);
                break;
            case 5:
                readSteps(reader);
                break;
            case 6:
                readPieces(reader);
                break;
            case 7:
                readColours(reader);
                break;
            case 14:
                readPlaces(reader);
                break;
        }
    }
}

}  // namespace

void game::readSequence(u32 reader, u32 sequence) { readAll<2>(reader, sequence); }

namespace {

// Takes 1 for the end.
void readSequenceBroken(u32 reader, u32 sequence) { readAll<1>(reader, sequence); }

}  // namespace

PORT(0x8012c02c, readSequence, readSequenceBroken)
