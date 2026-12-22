#include "ported.h"
#include "registry.h"

// 80123f14  s32 showZone(Scene* scene, s16 zone, s16 isLoaded)
//
// Puts one of the zones of a room on the screen, so one of its cameras. Does nothing and returns 0 when no shade was asked for (requestShade, 801239f8h: the halfword at 801adc88h is zero), when the one after it is 1, or when the zone isn't one of those there are, by the byte at +10h of the scene. A negative one isn't caught.
// Otherwise it zeroes the number of the next palette and the count of the shades, the halfwords at 801ae20ch and 801ae20eh. Of a zone there are two records: 20 bytes in the list at +14h of the scene, and 8 in the one at +18h. The second may be missing, when that list's address and the zone are both 0; without it
// there are no pictures.
// With it, and with isLoaded zero, loadAnyhow (8011c454h) reads the file whose number is its first halfword to the address in the word at 80191318h, from the archive whose address is in the list at 80191290h, by the word at +0 of the scene: the part of the game. Then 8018842ch with the unsigned halfwords at +2 and +4 of the first
// record, as setView (801495f4h) has it, and the camera, 801885c8h, as in setCamera (8012391ch). The halfword at +2 of the second record is how many shades there are, and the word at +4 the address of them, 16 bytes each: addShadePicture (80124084h) for each.
// At last setHitSource (8013d8c8h) with 0 and -1, and the zone's number goes to the byte at +11h of the scene. Returns 1.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 source>
s32 show(u32 scene, s16 zone, s16 isLoaded) {
    if (!read<u16>(0x801adc88) || read<s16>(0x801adc8a) == 1) return 0;
    if (read<u8>(scene + 0x10) - 1 < zone) return 0;
    write<u16>(0x801ae20c, 0);
    write<u16>(0x801ae20e, 0);
    const u32 record = read<u32>(scene + 0x14) + zone * 20, shades = read<u32>(scene + 0x18) + zone * 8;
    if (shades && !isLoaded) {
        loadAnyhow(read<u32>(0x80191290 + read<u32>(scene) * 4), read<u16>(shades), read<u32>(0x80191318));
    }
    library::setLens(read<u16>(record + 2), read<u16>(record + 4));
    const Ptr<s16> numbers{record + 6};
    library::lookFrom(numbers[0], numbers[1], numbers[2], numbers[3], numbers[4], numbers[5], read<u16>(record));
    if (shades) {
        for (s32 i = 0; i < read<u16>(shades + 2); i++) addShadePicture(read<u32>(shades + 4) + i * 16);
    }
    setHitSource(0, source);
    write<u8>(scene + 0x11, zone);
    return 1;
}

}  // namespace

s32 game::showZone(u32 scene, s16 zone, s16 isLoaded) { return show<-1>(scene, zone, isLoaded); }

namespace {

// Has 0 for the source.
s32 showZoneBroken(u32 scene, s16 zone, s16 isLoaded) { return show<0>(scene, zone, isLoaded); }

}  // namespace

PORT(0x80123f14, showZone, showZoneBroken)
