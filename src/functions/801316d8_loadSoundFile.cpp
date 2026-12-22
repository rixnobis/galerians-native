#include "ported.h"
#include "registry.h"

// 801316d8  u32 loadSoundFile()
//
// Starts loading (startLoading, 8011c39ch) file 158 of the archive at 801ad0c8h, the one with the banks of sounds, to the address in the word at 80191318h.
//
// Side effects: that one's, whose result is returned.

using namespace game;

namespace {

u32 loadSoundFile() { return startLoading(0x801ad0c8, 158, read<u32>(0x80191318)); }

u32 loadSoundFileBroken() { return startLoading(0x801ad0c8, 157, read<u32>(0x80191318)); }

}  // namespace

PORT(0x801316d8, loadSoundFile, loadSoundFileBroken)
