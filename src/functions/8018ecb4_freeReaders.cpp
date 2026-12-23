#include "ported.h"
#include "registry.h"

// 8018ecb4  void freeReaders()
//
// All eight readers from 801eb588h on, 40 bytes each, are free: -3 in the first word, see findReader (8018ece0h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 count>
void freeAll() {
    for (u32 i = 0; i < count; i++) write<s32>(0x801eb588 + i * 40, -3);
}

void freeReaders() { freeAll<8>(); }
void freeReadersBroken() { freeAll<7>(); }

}  // namespace

PORT(0x8018ecb4, freeReaders, freeReadersBroken)
