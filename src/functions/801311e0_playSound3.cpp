#include "ported.h"
#include "registry.h"

// 801311e0  void playSound3()
//
// Plays one fixed sound of the bank the word at 801bfa2ch points at, with playNote (8012fe14h): tone 0, program 3, key 64, volume 80 on both sides, the next voice of the ring.
// One of the sounds of the menus, going by the callers.
//
// Side effects: those of playNote. No caller uses what it returns, the voice.

using namespace game;

void game::playSound3() { playNote(Ptr<Bank>(read<u32>(0x801bfa2c)), 0, 3, 64, 80, 80, -1); }

namespace {

// Another program.
void playSound3Broken() { playNote(Ptr<Bank>(read<u32>(0x801bfa2c)), 0, 4, 64, 80, 80, -1); }

}  // namespace

PORT(0x801311e0, playSound3, playSound3Broken)
