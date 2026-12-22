#include "ported.h"
#include "registry.h"

// 80126c74  void leaveScene(Scene* scene, s16 stays)
//
// What there is to do when a scene is left. With stays zero it first waits for the next frame (8018539ch), zeroes the three halfwords at 801912dah, 801912dch and 801912deh, which say where the player goes next (the second and third are setNextRoom's and setNextPlace's, 80126708h and 80126714h), calls setMode with 0, and sets
// bits 1 to 4 of the word at +0ae8h of the scene. Which end of the game that is, dying or giving up, can't be told from here.
// In any case it stops all sounds (stopAll, 80130764h) and drops the banks of the room (freeBanks, 8012f998h).
//
// 80127dfc  void setMode(s16 mode)
//
// Sets the halfword at 801afea0h. 80127e08h takes it for the index in a table of tasks at 80191328h, 12 bytes for each, and starts the one it finds: the big parts of the game, I think.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

}  // namespace

void game::setMode(s16 mode) { write<u16>(0x801afea0, mode); }

namespace {

// Writes a byte only.
void setModeBroken(s16 mode) { write<u8>(0x801afea0, mode); }

template <u32 flags>
void leave(u32 scene, s16 stays) {
    if (!stays) {
        library::nextFrame();
        write<u16>(0x801912da, 0);
        write<u16>(0x801912dc, 0);
        write<u16>(0x801912de, 0);
        write<u32>(scene + 0xae8, read<u32>(scene + 0xae8) | flags);
        setMode(0);
    }
    stopAll();
    freeBanks();
}

}  // namespace

void game::leaveScene(u32 scene, s16 stays) { leave<0x1e>(scene, stays); }

namespace {

// Forgets bit 4.
void leaveSceneBroken(u32 scene, s16 stays) { leave<0xe>(scene, stays); }

}  // namespace

PORT(0x80127dfc, setMode, setModeBroken)
PORT(0x80126c74, leaveScene, leaveSceneBroken)
