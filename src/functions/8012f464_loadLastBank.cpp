#include "ported.h"
#include "registry.h"

// 8012f464  Bank* loadLastBank(const u32* notes, s16 kind, Bank* bank)
//
// Closes the library's samples number 15 and loads others there, with loadBank (8012f228h): from the file at the address in the word at 80191318h, with the data going to the address in the one at 80191304h. Returns the bank, or null when it couldn't be loaded.
//
// Side effects: those.

using namespace game;

namespace {

template <s16 number>
u32 load(u32 notes, s16 kind, u32 bank) {
    library::vabClose(number);
    return s16(loadBank(read<u32>(0x80191318), notes, kind, bank, read<u32>(0x80191304))) ? bank : 0;
}

}  // namespace

u32 game::loadLastBank(u32 notes, s16 kind, u32 bank) { return load<15>(notes, kind, bank); }

namespace {

u32 loadLastBankBroken(u32 notes, s16 kind, u32 bank) { return load<14>(notes, kind, bank); }

}  // namespace

PORT(0x8012f464, loadLastBank, loadLastBankBroken)
