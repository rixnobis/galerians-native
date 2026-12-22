#include "ported.h"
#include "registry.h"

// 80126a78  void startRoom(Scene* scene)
//
// Gets a room ready to play, with nothing left of the one before. The scene's number of the place to start at, +0ch, is the halfword at 801912deh, which setNextPlace (80126714h) sets.
// Then everything is reset: setLimit (80125e98h) with 0, resetEffects (80123ad0h), forgetMenu, the halfwords at 801af300h, 80193924h and 8019321ch, clearSounds (8013003ch), for each of the four actors setRecord (80130994h) with the word at 801bfa2ch and the four words at 801912c8h, freeBanks (8012f998h), resetNumbers (8012e3a8h),
// setAfterMovie with nothing, resetMenu, resetFight (80147144h), numberRecords (801464ach), clearBlocks (8013a038h), clearEntries (8012c8a4h), clearProgress (801494d0h), and resetActor (8013b2c0h) for each actor.
// Then choose (8012eb80h) finds the list of the places for the scene, the word at +38h, by the room, the halfword at +4. It has 8 bytes for each place: the number of a file, which loadSlot (8011d0a8h) reads into slot 0, and a function. forgetScript and resetEvent (80125e68h) come before two tasks are started with the scene, in any free
// slot: the function 80126250h, and the one of the place. The first one's second argument isn't given: it is what is left in $a3. The slot the second gets goes to the halfword at 801af302h, and the halfword at 80193250h, how many tasks there are for something to be seen, becomes 0.
// In between the place is marked as visited: from +820h on the scene has 64 bits for each room, one for each place. The second task gets the high half of that bit as its second argument; that is what happens to be in $a3, too.
//
// 8011fe38  void setAfterMovie(u32 function)
//
// Sets the word at 801adb30h, a function that showMovie (8011fe44h) calls after some movies.
//
// 80128e4c  void resetMenu()
//
// The halfword at 801afeaah becomes -1 and the one at 80191340h 0: no menu, and none asked for.
//
// 80129a08  void forgetMenu()
//
// Only the second of those.
//
// 80129ba8  void forgetScript()
//
// The halfword at 80191444h, the slot of the task runScriptAt (80129af4h) starts, becomes -1.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 none>
void setAfterMovieTo(u32 function) { write<u32>(0x801adb30, function + none); }

void setAfterMovie(u32 function) { setAfterMovieTo<0>(function); }
void setAfterMovieBroken(u32 function) { setAfterMovieTo<1>(function); }

template <s16 value>
void forget() { write<u16>(0x80191340, value); }

void forgetMenu() { forget<0>(); }
void forgetMenuBroken() { forget<1>(); }

template <s16 number>
void reset() {
    write<u16>(0x801afeaa, number);
    forgetMenu();
}

void resetMenu() { reset<-1>(); }
void resetMenuBroken() { reset<0>(); }

template <s16 slot>
void forgetSlot() { write<u16>(0x80191444, slot); }

void forgetScript() { forgetSlot<-1>(); }
void forgetScriptBroken() { forgetSlot<0>(); }

template <u32 places>
void start(u32 scene) {
    const Ref<s16> place{scene + 12};
    write<u16>(scene + 12, read<u16>(0x801912de));
    setLimit(Ptr<Scene>(scene), 0, 0);
    resetEffects();
    forgetMenu();
    write<u16>(0x801af300, 0);
    write<u16>(0x80193924, 0);
    write<u16>(0x8019321c, 0);
    clearSounds();
    for (s32 i = 0; i < 4; i++) setRecord(Ptr<s16>((c_actors + i).address()), read<u32>(0x801bfa2c), Ptr<u32>(0x801912c8));
    freeBanks();
    resetNumbers();
    setAfterMovie(0);
    resetMenu();
    resetFight(scene);
    numberRecords();
    clearBlocks();
    clearEntries();
    clearProgress();
    for (s32 i = 0; i < 4; i++) resetActor((c_actors + i).address());
    // choose
    write<u32>(scene + 0x38, read<u32>(0x80191be0 + read<s16>(scene + 4) * 4));
    const u32 entry = read<u32>(scene + 0x38) + read<s16>(0x801912de) * 8;
    loadSlot(0, read<s16>(entry));
    forgetScript();
    resetEvent(scene);
    library::startTask(0x80126250, 0, scene, leftoverA3());
    const unsigned long long bit = 1ull << (place & (places - 1));
    const u32 visited = scene + 0x820 + read<s16>(scene + 4) * 8;
    write<u32>(visited, read<u32>(visited) | u32(bit));
    write<u32>(visited + 4, read<u32>(visited + 4) | u32(bit >> 32));
    write<u16>(0x801af302, library::startTask(read<u32>(entry + 4), 0, scene, u32(bit >> 32)));
    write<u16>(0x80193250, 0);
}

}  // namespace

void game::startRoom(u32 scene) { start<64>(scene); }

namespace {

// Has 32 bits for a room.
void startRoomBroken(u32 scene) { start<32>(scene); }

}  // namespace

PORT(0x8011fe38, setAfterMovie, setAfterMovieBroken)
PORT(0x80128e4c, resetMenu, resetMenuBroken)
PORT(0x80129a08, forgetMenu, forgetMenuBroken)
PORT(0x80129ba8, forgetScript, forgetScriptBroken)
PORT(0x80126a78, startRoom, startRoomBroken)
