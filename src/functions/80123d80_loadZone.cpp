#include "ported.h"
#include "registry.h"

// 80123d80  u32 loadZone(Scene* scene, s16 zone)
//
// Starts loading (startLoading, 8011c39ch) what belongs to one of the zones of a room, to the address in the word at 80191318h. The file's number is the first halfword of the zone's 8 bytes, at the address at +18h of the scene, and the archive the one at the address in a table from 80191290h on, by the word at +0 of the scene.
// Returns 0 without doing anything when there is no such zone, by the number of them at +10h, and else what startLoading returns.
//
// Side effects: that one's.

using namespace game;

namespace {

template <s32 beyond>
u32 load(u32 scene, s16 zone) {
    if (read<u8>(scene + 16) - 1 + beyond < zone) return 0;
    const u32 archive = read<u32>(0x80191290 + read<u32>(scene) * 4);
    return startLoading(archive, read<u16>(read<u32>(scene + 0x18) + zone * 8), read<u32>(0x80191318));
}

}  // namespace

u32 game::loadZone(u32 scene, s16 zone) { return load<0>(scene, zone); }

namespace {

// Has one zone less.
u32 loadZoneBroken(u32 scene, s16 zone) { return load<-1>(scene, zone); }

}  // namespace

PORT(0x80123d80, loadZone, loadZoneBroken)
