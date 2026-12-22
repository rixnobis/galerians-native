#include "ported.h"
#include "registry.h"

// 8013a2cc  void buildPlayer(Model* model, const u16* data)
//
// Builds the primitives of a model with parts in fixed places, like buildModel (8013a704h): in memory from the word at 80192f68h on, after halve (8013a14ch), and with the same data for each part, which is why I take the piece they share from there. That it is the player's is a guess: the places are those of a big structure, and there is one caller.
// There are 19 sets of shapes in the data, for the numbers 1 to 21 but 6 and 9. Up to 15 a number is the part's at +8ch + 244 * number of the model. Those from 16 to 21 are 132 bytes each somewhere else: at +13b0h, +0fcch, +10c0h, +1434h, +11b4h and +12a8h.
// Whether a part is blended is bit 0 of the halfword at +6ch, and how, its bits 1 and 2, go to bits 5 and 6 of the texture page, the halfword at +64h; the first palette is the one at +68h. pushBlock (8013a080h) gets the memory behind the last one.
// Then the 132 bytes at +13b0h are copied to part 6 and those at +1434h to part 9: they are two versions of a part, and these the ones to start with. At last 8018b320h fills in the four lots to draw from, for part 1 up to the signed halfword at +1398h less one. For the parts from 16 on it isn't called unless that halfword goes that far.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 last>
void build(u32 model, u32 data) {
    static constexpr u16 c_places[] = {0x13b0, 0xfcc, 0x10c0, 0x1434, 0x11b4, 0x12a8};
    u32 memory = halve(read<u32>(0x80192f68));
    write<u32>(0x80192f68, memory);
    for (s32 i = 1; i < 22; i++) {
        if (i == 6 || i == 9) continue;
        const u32 part = model + (i < 16 ? 0x8c + i * 244 : c_places[i - 16]);
        // The halfwords are read again after the shapes, but nothing there is changed by them.
        const u16 mode = read<u16>(model + 0x6c);
        buildShapes(data, memory, part, mode & 1, read<u16>(model + 0x64) | (mode & 6) << 4, read<u16>(model + 0x68));
    }
    pushBlock(memory);
    for (u32 at = 0; at < 132; at += 4) write<u32>(model + 0x644 + at, read<u32>(model + 0x13b0 + at));
    for (u32 at = 0; at < 132; at += 4) write<u32>(model + 0x920 + at, read<u32>(model + 0x1434 + at));
    for (s32 i = 1; i < read<s16>(model + 0x1398) + last; i++) library::sortShapes(model + 0x8c + i * 244);
}

}  // namespace

void game::buildPlayer(u32 model, u32 data) { build<0>(model, data); }

namespace {

// Leaves out the last part at the end.
void buildPlayerBroken(u32 model, u32 data) { build<-1>(model, data); }

}  // namespace

PORT(0x8013a2cc, buildPlayer, buildPlayerBroken)
