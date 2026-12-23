#include "screens.h"
#include "registry.h"

// 801882a8  void setUpTables()
//
// Sets up the two buffers for the picture as setUpScreen (80188024h) does, and an ordering table for each, but neither the middle of the screen nor what is in the video memory. The tables are at 801e25a0h, 4596 entries each, one behind the other; the address goes to the word at +112 of the buffer, and ClearOTagR (80179208h) empties it.
// In the end the word at 801e258ch, the number of the buffer, is 1, and the one at 801eb578h, the address of the one that is drawn, 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 entries>
void setUp() {
    for (u32 i = 0; i < 2; i++) {
        const u32 table = 0x801e25a0 + i * entries * 4;
        write<u32>(screens::c_buffers + i * 120 + 112, table);
        call(0x80179208, table, entries);
    }
    screens::setUpBoth(1);
    write<u32>(0x801e258c, 1);
    write<u32>(0x801eb578, 0);
}

void setUpTables() { setUp<4596>(); }
void setUpTablesBroken() { setUp<4595>(); }

}  // namespace

PORT(0x801882a8, setUpTables, setUpTablesBroken)
