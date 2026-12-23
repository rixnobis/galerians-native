#include "ported.h"
#include "registry.h"

// 80190920  u32 isStreamBusy(u32 stream)
//
// Returns the lowest two bits of the word at +20 of a stream (openStream, 80190658h): 1 for one that plays, and 2 while its sound isn't there yet.
//
// Side effects: none.

using namespace game;

namespace {

u32 isStreamBusy(u32 stream) { return read<u32>(stream + 20) & 3; }
u32 isStreamBusyBroken(u32 stream) { return read<u32>(stream + 20) & 1; }

}  // namespace

PORT(0x80190920, isStreamBusy, isStreamBusyBroken)
