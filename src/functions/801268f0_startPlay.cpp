#include "ported.h"
#include "registry.h"

// 801268f0  void startPlay(Scene* scene, s16 isNew)
//
// Gets the scene ready to be played, once for a game. clearActors (8013b274h), and the halfword at 801af2feh becomes 0. The three halfwords at 801912dah, 801912dch and 801912deh say where the player goes next: setNextPart, setNextRoom (80126708h) and setNextPlace (80126714h).
// With 1 for the second argument it is a new game: the word at +0ae4h of the scene becomes zero, 80126720h gets the scene and the address of its +48h, the halfwords at +0eh and +6 become -1, all three of where to go 0, and 80165f40h gets the scene. No session has started one, so those two stay in the guest.
// Otherwise the scene is one that was saved: the room, the halfword at +4, is copied to +6, and the place, +0ch, to +0eh, and with the part, the low half of the word at +0, they are where to go.
// Then prepareShades (80123a08h), resetPanels (80134cc4h) and loadMenuPictures (80134758h).
//
// 801266fc  void setNextPart(s16 part)
//
// Sets the halfword at 801912dah.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 more>
void setPart(s16 part) { write<u16>(0x801912da, part + more); }

}  // namespace

void game::setNextPart(s16 part) { setPart<0>(part); }

namespace {

void setNextPartBroken(s16 part) { setPart<1>(part); }

template <u16 none>
void start(u32 scene, s16 isNew) {
    write<u16>(0x801af2fe, 0);
    clearActors();
    if (isNew == 1) {
        write<u32>(scene + 0xae4, 0);
        call(0x80126720, scene, scene + 0x48);
        write<u16>(scene + 14, none);
        write<u16>(scene + 6, none);
        setNextPart(0);
        setNextRoom(0);
        setNextPlace(0);
        call(0x80165f40, scene);
    } else {
        write<u16>(scene + 14, read<u16>(scene + 12));
        write<u16>(scene + 6, read<u16>(scene + 4));
        setNextPart(read<s16>(scene));
        setNextPlace(read<s16>(scene + 12));
        setNextRoom(read<s16>(scene + 4));
    }
    prepareShades();
    resetPanels();
    loadMenuPictures();
}

}  // namespace

void game::startPlay(u32 scene, s16 isNew) { start<0xffff>(scene, isNew); }

namespace {

// Has 0 for none.
void startPlayBroken(u32 scene, s16 isNew) { start<0>(scene, isNew); }

}  // namespace

PORT(0x801266fc, setNextPart, setNextPartBroken)
PORT(0x801268f0, startPlay, startPlayBroken)
