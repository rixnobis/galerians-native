#include "ported.h"
#include "registry.h"

// 8012f628  Bank* replaceLastBank(const u32* notes)
//
// Has the last bank of sounds make way for those of file 72. Closes its samples with SsVabClose, by the halfword at +2 of it, 28 bytes each from 801bfa30h on. The count, the halfword at 80191e88h, goes down by one, and the bytes in use, the word at 80191e8ch, by the word at +18h of the bank, the size of its music. The size of its head, at +0ch, isn't taken off, though dropFirstKind (8012f70ch) does take both.
// Then reads file 72 of the archive at 801ad0c8h (loadAnyhow, 8011c454h) to the address in the word at 80191318h, and gives it to loadBanks (8012ee60h) with the notes, 72 for the kind, the list and the address in the word at 80191308h. Returns the address the bank had that was dropped, where the first of the new ones is, whatever loadBanks says.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <s32 kind>
u32 replace(u32 notes) {
    const u32 banks = 0x801bfa30;
    const Ref<u16> count{0x80191e88};
    const Ref<u32> used{0x80191e8c};
    const u32 last = banks + s16(count - 1) * 28;
    library::vabClose(read<s16>(last + 2));
    const s16 left = count - 1;
    write<u32>(used.address(), used - read<u32>(last + 24));
    write<u16>(count.address(), left);
    loadAnyhow(0x801ad0c8, kind, read<u32>(0x80191318));
    loadBanks(read<u32>(0x80191318), notes, kind, banks, read<u32>(0x80191308));
    return banks + left * 28;
}

u32 replaceLastBank(u32 notes) { return replace<72>(notes); }

// Another file.
u32 replaceLastBankBroken(u32 notes) { return replace<73>(notes); }

}  // namespace

PORT(0x8012f628, replaceLastBank, replaceLastBankBroken)
