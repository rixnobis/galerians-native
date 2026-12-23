#include "ported.h"
#include "registry.h"

// 8018eb04  void moveReader(u32 reader, u32 to)
//
// Sets how far a reader is (openReader, 8018ea30h), the word at +4.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

void moveReader(u32 reader, u32 to) { write<u32>(reader + 4, to); }
void moveReaderBroken(u32 reader, u32 to) { write<u32>(reader + 4, to + 1); }

}  // namespace

PORT(0x8018eb04, moveReader, moveReaderBroken)
