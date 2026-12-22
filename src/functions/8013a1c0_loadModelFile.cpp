#include "ported.h"
#include "registry.h"

// 8013a1c0  u32 loadModelFile(void* to, u32 number)
//
// Starts loading (startLoading, 8011c39ch) a file of the archive at 801ad050h, to an address.
//
// Side effects: that one's, whose result is returned.

using namespace game;

namespace {

}  // namespace

u32 game::loadModelFile(u32 to, u32 number) { return startLoading(0x801ad050, number, to); }

namespace {

u32 loadModelFileBroken(u32 to, u32 number) { return startLoading(0x801ad050, number + 1, to); }

}  // namespace

PORT(0x8013a1c0, loadModelFile, loadModelFileBroken)
