#include "ported.h"
#include "registry.h"

// 80130eac  void placeSound(const s16* place, s16 volume, s16* left, s16* right)
//
// Works out how loud a sound at a place in the room, x and z as two halfwords, is on each side for the player. With d the distance between the two, by SquareRoot0, on the player's position without its fraction,
// and everything unsigned from here to the volume:
//   volume   less volume * 100 / (range / 4) * (d / 4) / 100, range being the word at 801bf7c4h, each step rounded down; not under zero. A range under 4 traps.
//   side     from the angle between the player's heading and the direction of the sound, by the library's ratan2, 4096 to a turn: 64 straight ahead, 0 a quarter of a turn one way, 127 a quarter the other way, and
//            64 or so behind. Then it is brought back toward 64 by (64 - side) * d' / 500, d' being d / 4 but at most 500: so a sound far away, that can't be heard well anyway, comes from the middle.
//            Not under 0 nor over 127 at any time
//   the two sides come from pan (80130dc0h) with that position and volume
// It also calls currentZoneData (80123e0ch) and does nothing with the result.
//
// Side effects: the two halfwords. Returns nothing.

using namespace game;

namespace {

s16 toPosition(s32 value) {
    const s16 cut = value;
    return cut < 0 ? 0 : cut < 128 ? cut : 127;
}

// Fractions of these are lost upward, which the division of the negated angle does.
s16 sideOf(u32 angle) {
    if (angle < 1024) return toPosition((-(angle * 64) >> 10) + 64);
    if (angle < 3072) return toPosition((angle * 127 >> 11) - 64);
    return toPosition((-(angle * 64) >> 10) + 319);
}

template <s32 limit>
void placeWith(s16 placeX, s16 placeZ, s16 volume, Ptr<s16> left, Ptr<s16> right) {
    const Actor player = *c_actors;
    const s16 x = player.position()[0] >> 12, z = player.position()[2] >> 12;
    const s32 dx = placeX - x, dz = placeZ - z;
    const u32 distance = u32(library::squareRoot0(dx * dx + dz * dz)) >> 2;
    const u32 range = read<u32>(0x801bf7c4) >> 2;
    if (range == 0) {
        fault(0x801bf7c4, "division by zero");
        return;
    }
    s16 loudness = volume - distance * (u32(volume * 100) / range) / 100;
    if (loudness < 0) loudness = 0;
    const s16 heading = wrapAngle(player.heading());
    const s32 direction = call<s32>(0x80178820, dx, dz);
    const s16 side = sideOf((direction - heading) & 0xfff);
    const s16 pull = distance <= limit ? distance : limit;
    const Stereo sides = panned(toPosition(side + (64 - side) * pull / 500), loudness);
    *left = sides.left;
    *right = sides.right;
}

}  // namespace

void game::placeSoundAt(s16 x, s16 z, s16 volume, Ptr<s16> left, Ptr<s16> right) { placeWith<500>(x, z, volume, left, right); }

namespace {

void placeSound(Ptr<s16> place, s16 volume, Ptr<s16> left, Ptr<s16> right) { placeSoundAt(place[0], place[1], volume, left, right); }

// Leaves it more to the side when it is far.
void placeSoundBroken(Ptr<s16> place, s16 volume, Ptr<s16> left, Ptr<s16> right) { placeWith<250>(place[0], place[1], volume, left, right); }

}  // namespace

PORT(0x80130eac, placeSound, placeSoundBroken)
