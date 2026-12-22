#include "ported.h"
#include "registry.h"

// 80131544  void setSounds(s16 row)
//
// Gives the player two pairs of records of 6 bytes, from a table that depends on the word at +0 of the scene: 80191c04h, or for 1, 2 and 3 80191c58h, 80191cf0h and 80191d74h. With the row's address row * 12
// into the table, the records are those at +6 and +0ch from there: their addresses go to +1848h and +1844h of the player.
// Then it makes copies of the two at 80191each and 80191eb2h, adds 2 to the byte at +2 of each, and puts their addresses in +1850h and +184ch.
// Last the halfword at +4 becomes 40 in the two of the table, which are changed for good, and 60 in the copies.
// They could be the sounds of the steps, by the kind of floor and room, in the way the notes of a bank (8012fd38h) are 6 bytes with the volume at +4; none of that is certain from here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 raise>
void set(s16 row) {
    const u32 which = read<u32>(0x801af308), player = c_actors.address();
    const u32 table = which == 1 ? 0x80191c58 : which == 2 ? 0x80191cf0 : which == 3 ? 0x80191d74 : 0x80191c04;
    const u32 first = table + row * 12 + 6, second = first + 6, copies = 0x80191eac;
    write<u32>(player + 0x1848, first);
    write<u32>(player + 0x1844, second);
    for (s32 i = 0; i < 6; i++) write<u8>(copies + i, read<u8>(first + i));
    for (s32 i = 0; i < 6; i++) write<u8>(copies + 6 + i, read<u8>(second + i));
    write<u32>(player + 0x1850, copies);
    write<u32>(player + 0x184c, copies + 6);
    write<u8>(copies + 2, read<u8>(copies + 2) + raise);
    write<u8>(copies + 8, read<u8>(copies + 8) + raise);
    write<u16>(first + 4, 40);
    write<u16>(second + 4, 40);
    write<u16>(copies + 4, 60);
    write<u16>(copies + 10, 60);
}

}  // namespace

void game::setSounds(s16 row) { set<2>(row); }

namespace {

// Raises them by one.
void setSoundsBroken(s16 row) { set<1>(row); }

}  // namespace

PORT(0x80131544, setSounds, setSoundsBroken)
