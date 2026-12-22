#include "ported.h"
#include "registry.h"

// 80131224  void loadPlayersSounds(Scene* scene, s16 isGiven, s16 number, const u32* notes)
//
// Loads three lots of sounds that stay, each with addBanks (8012f3bch), which gets the scene, the number of a file and a list of notes, and returns the address of the first of the new banks.
//   The first is given by the third and fourth argument, or, when the second is zero, by the part of the game, the word at +0 of the scene: 65, 68, 69 or 70 for 0 to 3, with the notes at 80191e5ch, 80191e64h, 80191e6ch or 80191e74h. Its address goes to the word at 801bfa2ch.
//   For the second the number is 176, with the notes at 80191e80h, when the halfword at 801af970h is 1, which is when the gauge of the use of power is full, and otherwise 178, with those at 80191e7ch; the word at 801bfa08h. It is the one replaceBanks (8012f4dch) puts others in the place of.
//   The third is 141, with the notes at 80191e84h, and what is returned isn't kept.
// For any other part both the number and the notes would be what happens to be in two registers. There are none.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 last>
void load(u32 scene, s16 isGiven, s16 number, u32 notes) {
    if (!isGiven) {
        const u32 part = read<u32>(scene);
        constexpr s16 numbers[] = {65, 68, 69, 70};
        if (part < 4) {
            number = numbers[part];
            notes = 0x80191e5c + part * 8;
        }
    }
    write<u32>(0x801bfa2c, addBanks(scene, number, notes));
    const bool isFull = read<u16>(0x801af970) == 1;
    write<u32>(0x801bfa08, addBanks(scene, isFull ? 176 : 178, isFull ? 0x80191e80 : 0x80191e7c));
    addBanks(scene, last, 0x80191e84);
}

}  // namespace

void game::loadPlayersSounds(u32 scene, s16 isGiven, s16 number, u32 notes) { load<141>(scene, isGiven, number, notes); }

namespace {

void loadPlayersSoundsBroken(u32 scene, s16 isGiven, s16 number, u32 notes) { load<142>(scene, isGiven, number, notes); }

}  // namespace

PORT(0x80131224, loadPlayersSounds, loadPlayersSoundsBroken)
