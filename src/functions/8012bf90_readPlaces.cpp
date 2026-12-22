#include "ported.h"
#include "registry.h"

// 8012bf90  void readPlaces(Reader* reader)
//
// Reads the places of a sequence, the pool drawParts (8012c4f0h) has its positions from. The sequence is the one being read in, at the address in the word at 801aff58h, and the stream one next16 (8012b6e4h) reads from. The memory comes from forward1 (8016571ch), whose three further arguments are leftovers the allocation doesn't look at.
// How many there are, 16 bits, isn't kept; the address of them, 8 bytes each, goes to +14h of the sequence. Each is two numbers of 16 bits, x and y, and a 0 behind them; the last two bytes are left as they are.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u16 behind>
void readAll(u32 reader) {
    const s32 count = next16(reader);
    const u32 places = forward1(count * 8, 0, 0, 0);
    write<u32>(read<u32>(0x801aff58) + 20, places);
    for (s32 i = 0; i < count; i++) {
        const Ptr<u16> place{places + i * 8};
        place[0] = next16(reader);
        place[1] = next16(reader);
        place[2] = behind;
    }
}

}  // namespace

void game::readPlaces(u32 reader) { readAll<0>(reader); }

namespace {

void readPlacesBroken(u32 reader) { readAll<1>(reader); }

}  // namespace

PORT(0x8012bf90, readPlaces, readPlacesBroken)
