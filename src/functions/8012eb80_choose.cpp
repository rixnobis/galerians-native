#include "ported.h"
#include "registry.h"

// 8012eb80  void choose(u8* thing, s16 number)
//
// Stores the word with that number of the table at 80191be0h in the word at thing+38h. The number isn't checked. The one caller has the scene for the thing.
//
// Side effects: that word. Returns nothing.

using namespace game;

namespace {

void choose(u32 thing, s16 number) { write<u32>(thing + 0x38, read<u32>(0x80191be0 + number * 4)); }

// Takes the one after it.
void chooseBroken(u32 thing, s16 number) { write<u32>(thing + 0x38, read<u32>(0x80191be4 + number * 4)); }

}  // namespace

PORT(0x8012eb80, choose, chooseBroken)
