#include "ported.h"
#include "registry.h"

// 8011f5fc  u32 loadPictureFile()
//
// Starts loading (startLoading, 8011c39ch) the first file of the archive at 801acea8h to the address in the word at 80191318h.
//
// Side effects: that one's, whose result is returned.

using namespace game;

namespace {

}  // namespace

u32 game::loadPictureFile() { return startLoading(0x801acea8, 0, read<u32>(0x80191318)); }

namespace {

u32 loadPictureFileBroken() { return startLoading(0x801acea8, 1, read<u32>(0x80191318)); }

}  // namespace

PORT(0x8011f5fc, loadPictureFile, loadPictureFileBroken)
