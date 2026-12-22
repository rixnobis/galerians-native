#include "ported.h"
#include "registry.h"

// 801201b8  void goThrough(Scene* scene, s16 room, s16 place, s16 door)
//
// Leaves a room for another: the screen fades out, the sound of the door is heard, and then the scene is told where to go. The sound comes from a table at 80191180h, 12 bytes for each kind of door: the number of a file of the archive at 801ad0c8h, the one with the sounds, in the halfword at +0, what loadLastBank wants for its
// notes in the word at +4, and the number of a note in the halfword at +8. Some values of door aren't in it: 90 and 91 have only steps, 99 nothing at all, and 95 and 96 take the sound of number 8, 95 with steps before it and 96 with steps after it.
//   1. startFade (8011cdach) with 0, -1 and 1. setFlag17 (801440cch) on the player, dropShadeRequest (801239d0h). With a sound, startLoading (8011c39ch) of its file to the address in the word at 80191318h.
//   2. Waits, a frame at a time (8018539ch) and at least one, until inputMode (8011ce38h) is zero, which is how far the fade is.
//   3. setAllStock (801303d8h) with 8. With a sound, waits, at least a frame, until sceneState (8011c38ch) says the file is there. Then 30 frames, counted up in the word at 801adb38h.
//   4. stopAll (80130764h) and freeBanks (8012f998h).
//   5. For 90, 95 and 91, the last after setSounds (80131544h) with 11: starts the task 80120524h in the last free slot, which plays the player's two sounds of steps, one, the other and the first again, at its frames 10, 30 and 50, and waits 60 frames, counted down in the same word.
//   6. With a sound, loadLastBank (8012f464h) with the bank at 801adb40h, and when that worked playBankNote (8012fd38h) in any voice.
//   7. For 96, setSounds with 1, 30 frames, the task of the steps and 60 frames, as before.
//   8. When the room isn't the one the scene is in, the halfword at +4: setNextRoom, and bit 1 of the scene's word at +0ae8h. In any case keepHealth (80148650h), setNextPlace, bit 2 of that word, and requestShade (801239f8h).
// The task of the steps isn't given its two arguments, so it gets whatever is in $a2 and $a3, and doesn't look at them. The port gives zeros.
//
// 80126708  void setNextRoom(s16 room), 80126714  void setNextPlace(s16 place)
//
// Set the halfwords at 801912dch and 801912deh.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

}  // namespace

void game::setNextRoom(s16 room) { write<u16>(0x801912dc, room); }

namespace {
}  // namespace

void game::setNextPlace(s16 place) { write<u16>(0x801912de, place); }

namespace {

// Each writes the other's.
void setNextRoomBroken(s16 room) { write<u16>(0x801912de, room); }
void setNextPlaceBroken(s16 place) { write<u16>(0x801912dc, place); }

const Ref<s32> c_counter{0x801adb38};

void waitFrames(s32 frames) {
    write<s32>(c_counter.address(), frames);
    do {
        write<s32>(c_counter.address(), c_counter - 1);
        library::nextFrame();
    } while (c_counter);
}

template <s32 forSteps>
void go(u32 scene, s16 room, s16 place, s16 door) {
    const auto steps = [] {
        library::startTask(0x80120524, -1, 0, 0);
        waitFrames(forSteps);
    };
    const s16 kind = door == 95 || door == 96 ? 8 : door;
    const bool sounds = kind != 99 && kind != 90 && kind != 91;
    const u32 sound = 0x80191180 + kind * 12;

    startFade(0, -1, 1);
    setFlag17(c_actors);
    dropShadeRequest();
    if (sounds) startLoading(0x801ad0c8, read<s16>(sound), read<u32>(0x80191318));
    do {
        library::nextFrame();
    } while (inputMode());
    setAllStock(8);
    if (sounds) {
        do {
            library::nextFrame();
        } while (sceneState());
    }
    write<s32>(c_counter.address(), 0);
    do {
        library::nextFrame();
        write<s32>(c_counter.address(), c_counter + 1);
    } while (c_counter < 30);
    stopAll();
    freeBanks();

    if (kind == 90 || door == 95 || kind == 91) {
        if (kind == 91) setSounds(11);
        steps();
    }
    if (sounds) {
        const u32 bank = loadLastBank(read<u32>(sound + 4), read<s16>(sound), 0x801adb40);
        if (bank) playBankNote(Ptr<Bank>(bank), read<s16>(sound + 8), -1);
    }
    if (door == 96) {
        setSounds(1);
        waitFrames(30);
        steps();
    }

    const Ref<u32> flags(scene + 0xae8);
    if (read<s16>(scene + 4) != room) {
        setNextRoom(room);
        write<u32>(flags.address(), flags | 2);
    }
    keepHealth(scene);
    setNextPlace(place);
    write<u32>(flags.address(), flags | 4);
    requestShade();
}

void goThrough(u32 scene, s16 room, s16 place, s16 door) { go<60>(scene, room, place, door); }

// Waits a frame less for the steps.
void goThroughBroken(u32 scene, s16 room, s16 place, s16 door) { go<59>(scene, room, place, door); }

}  // namespace

PORT(0x80126708, setNextRoom, setNextRoomBroken)
PORT(0x80126714, setNextPlace, setNextPlaceBroken)
PORT(0x801201b8, goThrough, goThroughBroken)
