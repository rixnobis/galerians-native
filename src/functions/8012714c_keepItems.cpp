#include "ported.h"
#include "registry.h"

// 8012714c  void keepItems(Scene* scene, s16 how)
//
// Gets the player and what he carries ready for a part of the game: takes everything away and gives him back what he keeps.
// Health, the halfword at +1824h of the player, and the one at +86ch of the scene become 200, the one at +68ch 1, and the one at +664h and the word at +688h zero. When the halfword at +668h is 1 it becomes 0, with replaceBanks (8012f4dch) for the notes at 80191e7ch and the file 178, and setHint (8014949ch) with zeroes. The halfwords at +182ch and +182eh of the player become 0.
// resetPanels (80134cc4h). The 64 bits at +6f8h say which items there are; they are cleared, and the lists behind them, see addItem (80134a9ch): the count at +7f6h is 0, 41 records of 4 bytes at +700h are zero, and 41 halfwords at +7a4h -1.
// By the second argument:
//   0   that is all, and twelve halfwords from +7f8h on are -1, but for the first three: 3, 4 and 4
//   1   addItem with 2, and with 30, 28, 29, 31, 32 and 36, in this order, for those that were there
//   2   before these 33, 34 and 35
//   3   and before those 39
//   other   nothing more
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 last>
void keep(u32 scene, s16 how) {
    const u32 player = c_actors.address();
    write<u16>(player + 0x1824, 200);
    write<u16>(scene + 0x86c, 200);
    const bool replaces = read<u16>(scene + 0x668) == 1;
    write<u16>(scene + 0x68c, 1);
    write<u16>(scene + 0x664, 0);
    write<u32>(scene + 0x688, 0);
    if (replaces) {
        replaceBanks(0x80191e7c, 178);
        write<u16>(scene + 0x668, 0);
        setHint(0, 0);
    }
    write<u16>(player + 0x182c, 0);
    write<u16>(player + 0x182e, 0);
    const u32 had[] = {read<u32>(scene + 0x6f8), read<u32>(scene + 0x6fc)};
    resetPanels();
    write<u32>(scene + 0x6f8, 0);
    write<u32>(scene + 0x6fc, 0);
    write<u16>(scene + 0x7f6, 0);
    for (u32 i = 0; i < 41; i++) {
        write<u32>(scene + 0x700 + i * 4, 0);
        write<u16>(scene + 0x7a4 + i * 2, 0xffff);
    }
    if (how == 0) {
        for (u32 i = 0; i < 12; i++) write<u16>(scene + 0x7f8 + i * 2, i == 0 ? 3 : i < 3 ? 4 : 0xffff);
    }
    if (how < 1 || how > 3) return;
    const auto giveBack = [&](s32 item) {
        if (had[item >> 5] >> (item & 31) & 1) addItem(scene, item);
    };
    if (how == 3) giveBack(39);
    if (how >= 2) {
        for (s32 item : {33, 34, 35}) giveBack(item);
    }
    addItem(scene, 2);
    for (s32 item : {30, 28, 29, 31, 32, last}) giveBack(item);
}

void keepItems(u32 scene, s16 how) { keep<36>(scene, how); }

// Another one last.
void keepItemsBroken(u32 scene, s16 how) { keep<37>(scene, how); }

}  // namespace

PORT(0x8012714c, keepItems, keepItemsBroken)
