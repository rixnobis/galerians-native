#include "ported.h"
#include "registry.h"

// 8012f3bc  Bank* addBanks(unused, u32 number, const u32* notes)
//
// Loads more banks of sounds behind those there are: reads the file with that number from the archive at 801ad0c8h (loadAnyhow, 8011c454h) to the address in the word at 80191318h, and gives it to loadBanks (8012ee60h) with the list at 801bfa30h and the address in the word at 80191308h. The number, as 16 bits with a sign, is the kind there.
// Returns the address of the first of them, by the halfword at 80191e88h from before, how many there were, 28 bytes each. When loadBanks returns 0 it is null.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 more>
u32 add(u32 number, u32 notes) {
    const u32 banks = 0x801bfa30;
    const s16 first = read<s16>(0x80191e88);
    loadAnyhow(0x801ad0c8, number, read<u32>(0x80191318));
    if (!loadBanks(read<u32>(0x80191318), notes, number, banks, read<u32>(0x80191308))) return 0;
    return banks + (first + more) * 28;
}

}  // namespace

u32 game::addBanks(u32, u32 number, u32 notes) { return add<0>(number, notes); }

namespace {

// Returns the second.
u32 addBanksBroken(u32, u32 number, u32 notes) { return add<1>(number, notes); }

}  // namespace

PORT(0x8012f3bc, addBanks, addBanksBroken)
